#include "StdAfx.h"

#ifndef _DEBUG

#include <dump/FLDumpInstaller.h>

#include "pch.h"
#include "bugslayerutil.h"
#include "CrashHandler.h"
#include "ExceptionHandler.h"
#include "..\Common\HwOption.h"	// Must not be included in COLA.

#include "../Neuz/DPCertified.h"
#include "../Neuz/DPLoginClient.h"
#include "../Neuz/DPClient.h"

extern	CDPCertified	g_dpCertified;
extern	CDPLoginClient	g_dpLoginClient;
extern	CDPClient		g_DPlay;


extern int g_hdr, g_Prev;
extern char	g_szVersion[];
extern HANDLE g_hMutex;
static volatile long s_nRecrvCnt = 0;
extern char   g_szLastFile[];


LONG	CrashHandlerExceptionFilter( EXCEPTION_POINTERS* pExPtrs );

//////////////////////////////////////////////////////////////////////////
class	FLClientDumper : public FLDumper
{
public:

	static FLDumper*	GetInstance();

private:

	bool	DoDump( T_DUMP_PARAM* pParam );

};

FLDumper*	FLClientDumper::GetInstance()
{
	static FLClientDumper cClientDumper;
	return &cClientDumper;
}

bool	FLClientDumper::DoDump( T_DUMP_PARAM* pParam )
{
	FLLOG_FLUSH();

	if( CrashHandlerExceptionFilter( pParam->pException ) == EXCEPTION_CONTINUE_SEARCH )
	{
		return false;
	}

	return true;
}
//////////////////////////////////////////////////////////////////////////


// ExceptionHandler start
void	InitEH()
{
	SetErrorMode(SetErrorMode(0) | SEM_FAILCRITICALERRORS|SEM_NOOPENFILEERRORBOX);

	FLDumpInstaller::Install( FLClientDumper::GetInstance() );
}

LONG	CrashHandlerExceptionFilter( EXCEPTION_POINTERS* pExPtrs )
{
	LONG lRet;
	if( InterlockedIncrement( &s_nRecrvCnt ) >= 3 )
		return EXCEPTION_CONTINUE_SEARCH;

	// In debug mode, do not show extra information and
	// by returning EXCEPTION_CONTINUE_SEARCH
	// let the programmer debug.
#ifdef _DEBUG
	lRet = EXCEPTION_CONTINUE_SEARCH ;
	return lRet;
#else
	lRet = EXCEPTION_EXECUTE_HANDLER;
#endif
	
	// Find out why it died.
	char szReason[ 1024*16 ] = {0, };
	FLSPrintf( szReason, _countof( szReason ), "%s rCnt=%d\r\n%s", g_szVersion, s_nRecrvCnt, GetFaultReason(pExPtrs) );

	FLStrcat( szReason, _countof( szReason ), "\n\n - Registers\n\n" );
	FLStrcat( szReason, _countof( szReason ), GetRegisterString(pExPtrs) );
	
	DWORD	dwOp = GSTSO_MODULE | GSTSO_SYMBOL;
	
	LPCTSTR szPtr = GetFirstStackTraceString( dwOp, pExPtrs);
	FLStrcat( szReason, _countof( szReason ), "\n\n" );
	if( szPtr )
		FLStrcat( szReason, _countof( szReason ), szPtr );
	else
		FLStrcat( szReason, _countof( szReason ), "(null)" );
	while(1)
	{
		szPtr = GetNextStackTraceString( dwOp, pExPtrs);
		if( szPtr == NULL )		
			break;
		FLStrcat( szReason, _countof( szReason ), "\n" );
		FLStrcat( szReason, _countof( szReason ), szPtr );
	}
	
	FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szReason );
	FLStrcat( szReason, _countof( szReason ), "\n" );

	{
		char szPacket[512] = {0, };	// Add the last packet to the log.
		FLSPrintf( szPacket, _countof( szPacket ), "%d:%d-", g_hdr, g_Prev );
		FLStrcat( szReason, _countof( szReason ), szPacket );

		FLSPrintf( szPacket, _countof( szPacket ), "YS%d %d %d-", g_Error_State.m_dwWndId, g_Error_State.m_bIsShowWnd, (int)g_Error_State.m_ch );
		FLStrcat( szReason, _countof( szReason ), szPacket );

		FLSPrintf( szPacket, _countof( szPacket ), "last Model:%s", g_szLastFile );
		FLStrcat( szReason, _countof( szReason ), szPacket );
	}

	if( g_DPlay.m_pDump != NULL && ( 8192 - lstrlen( szReason ) ) > ( g_DPlay.m_nDumpSize * 2 ) )
	{
		FLStrcat( szReason, _countof( szReason ), "\r\ndump\r\n" );
		char s[8];
		for( int i = 0; i < g_DPlay.m_nDumpSize; i++ )
		{
			FLSPrintf( s, _countof( s ), "%02x", g_DPlay.m_pDump[i] );
			FLStrcat( szReason, _countof( szReason ), s );
		}
	}

	//gmpbigsun( 2010_0624 ) : Leave extra information in the log
	FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szReason );

	// The client is single-threaded, so this code seems possible.
	g_dpCertified.DeleteDPObject();
	g_DPlay.DeleteDPObject();
	g_dpLoginClient.DeleteDPObject();

	if( g_hMutex )
		CloseHandle( g_hMutex );

	return lRet;
}

#endif // not debug
