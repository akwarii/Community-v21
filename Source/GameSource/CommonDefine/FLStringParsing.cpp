#include "StdAfx.h"
#include "FLStringParsing.h"

FLSkillStringParsing::FLSkillStringParsing()
{

}

FLSkillStringParsing::~FLSkillStringParsing()
{

}

FLSkillStringParsing* FLSkillStringParsing::GetInstance()
{
	static FLSkillStringParsing xSkillStringParsing;

	return	&xSkillStringParsing;
}

bool	FLSkillStringParsing::GetDataFromString( TCHAR* pszSkillString, std::vector<T_SKILL_DATA> & vecSkillData )
{
	int nLen = _tcslen( pszSkillString );

	if( nLen <= 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Length is Invalid" ) );
		return	false;
	}

	if( pszSkillString[nLen - 1] != '$' )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "String end is not $" ) );

		return false;
	}


	int nCount = 0;
	while( pszSkillString[nCount] != '$' )
	{
		T_SKILL_DATA tSkillData	= { 0 };

		tSkillData.wType		= (WORD)GetIntFromStr( pszSkillString, &nCount );

		tSkillData.wId			= (WORD)GetIntFromStr( pszSkillString, &nCount );
		//////////////////////////////////////////////////////////////////////////
		//	BEGIN101109	Changed the ID that was created because of duplicate use of EXP increase

		if( tSkillData.wType == BUFF_ITEM )
		{
			tSkillData.wId = static_cast< WORD >( FLBuffGroups::GetInstance().Group( tSkillData.wId ) );	// Item/BuffGroups.csv
		}
		//////////////////////////////////////////////////////////////////////////
		// BEGIN110217 Removed absolute-time buff type. Use bAbsoluteTime of item spec.
		else if( tSkillData.wType == BUFF_ITEM2 )
		{
			tSkillData.wType = BUFF_ITEM;
		}
		// END110217 Removed absolute-time buff type. Use bAbsoluteTime of item spec.
		//////////////////////////////////////////////////////////////////////////

		//	END101109	Changed the ID that was created because of duplicate use of EXP increase
		//////////////////////////////////////////////////////////////////////////
		tSkillData.dwLevel		= (DWORD)GetIntFromStr( pszSkillString, &nCount );
		tSkillData.dwTotal		= (DWORD)GetInt64FromStr( pszSkillString, &nCount );
		tSkillData.nAdjValue	= GetIntFromStr( pszSkillString, &nCount );

		++nCount;

		if( tSkillData.wType == 0 && tSkillData.wId == 0 && tSkillData.dwLevel == 0 && tSkillData.dwTotal == 0 )
		{
			continue;
		}

		//////////////////////////////////////////////////////////////////////////
		// Delete existing ticket buff
		if( tSkillData.wType == BUFF_ITEM )
		{
			PT_ITEM_SPEC pSpec	= g_xSpecManager->GetSpecItem( tSkillData.wId );
			if( pSpec == NULL )
			{
				continue;
			}
			else if( pSpec->dwItemKind3 == IK3_TICKET )
			{
				continue;
			}
		}
		//////////////////////////////////////////////////////////////////////////

		vecSkillData.push_back( tSkillData );
	}
	return true;
}

int		FLSkillStringParsing::GetIntFromStr( TCHAR* pBuf, int* pLocation )
{
	TCHAR szBuf[50] = { 0 };
	int nCount=0;

	if( pBuf[*pLocation] == '/' )
	{
		return 0;
	}

	bool bEnd = false;
	while( pBuf[*pLocation] != ',' && pBuf[*pLocation] != 0 )
	{
		szBuf[nCount] = pBuf[*pLocation];
		nCount++;
		(*pLocation)++;

		if( pBuf[*pLocation] == '/' )
		{
			bEnd = true;
			break;
		}
	}

	szBuf[nCount] = 0;
	if( bEnd == false )
	{
		(*pLocation)++;
	}

	return _tstoi( szBuf );
}

__int64		FLSkillStringParsing::GetInt64FromStr( TCHAR* pBuf, int* pLocation )
{
	TCHAR szBuf[50] = { 0 };
	int nCount=0;

	if( pBuf[*pLocation] == '/' )
	{
		return 0;
	}

	bool bEnd = false;
	while( pBuf[*pLocation] != ',' && pBuf[*pLocation] != 0 )
	{
		szBuf[nCount] = pBuf[*pLocation];
		nCount++;
		(*pLocation)++;

		if( pBuf[*pLocation] == '/' )
		{
			bEnd = true;
			break;
		}
	}

	szBuf[nCount] = 0;
	if( bEnd == false )
	{
		(*pLocation)++;
	}

	return _tstoi64( szBuf );
}
