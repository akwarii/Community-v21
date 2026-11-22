#include "StdAfx.h"
#include "Network.h"

#include "DPCertified.h"
#include "DPLoginClient.h"
#include "DPClient.h"

extern	CDPCertified	g_dpCertified;
extern	CDPLoginClient	g_dpLoginClient;
extern	CDPClient		g_DPlay;

static char* g_szText[] =
{
	"CERT_CONNECTED",
	"CERT_CONNECT_FAIL",
	"CERT_SRVR_LIST",
	"CERT_ERROR",
	"LOGIN_CONNECTED",
	"LOGIN_CONNECT_FAIL",
	"LOGIN_PLAYER_LIST",
	"LOGIN_AUTHKEY_ERROR",
	"LOGIN_CACHE_ADDR",
	"CACHE_CONNECTED",
	"CACHE_CONNECT_FAIL",
	"LOGIN_REQ_PREJOIN",
	"LOGIN_ACK_PREJOIN",
	"CACHE_ACK_JOIN",
	"LOGIN_ERROR",
	"CERT_DISCONNECT",
	"LOGIN_DISCONNECT",
	"CACHE_DISCONNECT",
	"CACHE_ERROR",
	"LOGIN_CONNECT_STEP_ERROR",
	"CACHE_CONNECT_STEP_ERROR",
};

////////////////////////////////////////////////////////////////////
// CNetwork
////////////////////////////////////////////////////////////////////

CNetwork& CNetwork::GetInstance()
{
	static CNetwork g_network;
	return g_network;
}


CNetwork::CNetwork()
{
}


CNetwork::~CNetwork()
{
}

void CNetwork::OnEvent( NETWORK_EVENT event )
{
	// the steps of a login (certifier -> login server -> cache/world server) are INFO; failures are ERROR.
	// The certifier closes its connection once it sent the server list, so CERT_DISCONNECT is normal.
	switch( event )
	{
	case CERT_ERROR:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: the certifier refused the login, error code %d" ), g_szText[event], g_dpCertified.GetErrorCode() );
		break;
	case LOGIN_ERROR:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: the login server answered with error code %d" ), g_szText[event], g_dpLoginClient.GetErrorCode() );
		break;
	case CACHE_ERROR:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: the game server answered with error code %d" ), g_szText[event], g_DPlay.GetErrorCode() );
		break;
	case CERT_CONNECT_FAIL:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: cannot connect to the certifier, network error %d" ), g_szText[event], g_dpCertified.GetDebugInfo( DPID_UNKNOWN ) );
		break;
	case CERT_DISCONNECT:
		FLINFO_LOG( NETWORK_LOG_NAME, _T( "%s: the certifier closed the connection (network code %d)" ), g_szText[event], g_dpCertified.GetNetError() );
		break;
	case LOGIN_CONNECT_FAIL:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: cannot connect to the login server, network error %d" ), g_szText[event], g_dpLoginClient.GetDebugInfo( DPID_UNKNOWN ) );
		break;
	case LOGIN_DISCONNECT:
		FLWARNING_LOG( NETWORK_LOG_NAME, _T( "%s: the login server closed the connection (network code %d)" ), g_szText[event], g_dpLoginClient.GetNetError() );
		break;
	case CACHE_CONNECT_FAIL:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: cannot connect to the game server, network error %d" ), g_szText[event], g_DPlay.GetDebugInfo( DPID_UNKNOWN ) );
		break;
	case CACHE_DISCONNECT:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s: lost the connection to the game server, network error %d" ), g_szText[event], g_DPlay.GetNetError() );
		break;
	case LOGIN_AUTHKEY_ERROR:
	case LOGIN_CONNECT_STEP_ERROR:
	case CACHE_CONNECT_STEP_ERROR:
		FLERROR_LOG( NETWORK_LOG_NAME, _T( "%s" ), g_szText[event] );
		break;
	default:
		FLINFO_LOG( NETWORK_LOG_NAME, _T( "%s" ), g_szText[event] );
		break;
	}
}
