#include "StdAfx.h"
#include "Tax.h"
#include "FLToml.h"

//sun: 12, Tax

#ifdef __DBSERVER
#include "../DatabaseServer/dptrans.h"
#include "post.h"
#include "../DatabaseServer/tlord.h"
#endif // __DBSERVER

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#endif // __WORLDSERVER

#include "defineText.h"
#include "guild.h"
extern CGuildMng g_GuildMng;

CTax::CTax(void)
{
	m_nMinTaxRate = 0;
	m_nMaxTaxRate = 0;

	m_mapTaxInfo.insert(std::make_pair(CONT_EAST, new __TAXINFO) );		// Eastern occupying guild - includes entrance fee
	m_mapTaxInfo.find( CONT_EAST )->second->mapTaxDetail.insert(std::make_pair( TAX_ADMISSION, new __TAXDETAIL ) );
	m_mapTaxInfo.insert(std::make_pair(CONT_WEST, new __TAXINFO) );		// Western occupying guild
	m_mapTaxInfo.insert(std::make_pair(CONT_ALL, new __TAXINFO) );		// Lord - includes entrance fee
	m_mapTaxInfo.find( CONT_ALL )->second->mapTaxDetail.insert(std::make_pair( TAX_ADMISSION, new __TAXDETAIL ) );

#ifdef __DBSERVER
	m_nTaxSecretRoomRate = 0;
	m_nTaxLordRate = 0;
	m_nAdmissionSecretRoomRate = 0;
	m_nAdmissionLordRate = 0;
	m_nDBSaveCount = 1;

	// Create DBController thread
	if( !m_taxDBController.CreateDbHandler( MIN(1) ) )	// Calls OnTimer() once per minute.
		FLERROR_LOG( PROGRAM_NAME, _T( "m_Controller.CreateDbHandler()" ) );
#endif // __DBSERVER
}

CTax::~CTax(void)
{
	for( TAXINFOMAP::iterator it = m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
	{
		__TAXINFO* taxInfo = it->second;
		if( taxInfo )
		{
			for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
			{
				__TAXDETAIL* taxDetail = it2->second;
				if( taxDetail )
					SAFE_DELETE( taxDetail );
			}
			taxInfo->mapTaxDetail.clear();
			SAFE_DELETE( taxInfo );
		}
	}

	m_mapTaxInfo.clear();

#ifdef __DBSERVER
	m_taxDBController.CloseDbHandler();
#endif // __DBSERVER
	m_vecdwOccupationShopItem.clear();
}


CTax* CTax::GetInstance( void )
{
	static CTax sTax;
	return &sTax;
}

__TAXINFO* CTax::GetTaxInfo( BYTE nContinent )	// Tax rate info of the continent
{
	if( m_mapTaxInfo.find( nContinent ) != m_mapTaxInfo.end() )
		return m_mapTaxInfo.find( nContinent )->second;
#ifndef __CLIENT
	else
		FLERROR_LOG( PROGRAM_NAME, _T( "Invalid continent info %x" ), nContinent );
#endif // __CLIENT

	return NULL;
}

#ifndef __DBSERVER
BYTE CTax::GetContinent( CMover* pMover )
{
	return CContinent::GetInstance()->GetArea( pMover );
}

float CTax::GetSalesTaxRate( BYTE nContinent )	// Sales tax rate of the continent
{
	if( nContinent == CONT_NODATA )
		return 0.0f;

	__TAXINFO* taxInfo = GetTaxInfo( nContinent );
	if( !taxInfo )
		return 0.0f;

	int nTaxRate = taxInfo->mapTaxDetail.find( TAX_SALES )->second->nTaxRate;
	return static_cast<float>(nTaxRate) * 0.1f * 0.1f;
}

float CTax::GetSalesTaxRate( CMover* pMover )
{
	BYTE nContinent = GetContinent( pMover );

	return GetSalesTaxRate( nContinent );
}

float CTax::GetPurchaseTaxRate( BYTE nContinent )	// Purchase tax rate of the continent
{
	if( nContinent == CONT_NODATA )
		return 0.0f;

	__TAXINFO* taxInfo = GetTaxInfo( nContinent );
	if( !taxInfo )
		return 0.0f;

	int nTaxRate = taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nTaxRate;
	return static_cast<float>(nTaxRate) * 0.1f * 0.1f;
}

float CTax::GetPurchaseTaxRate( CMover* pMover )
{
	BYTE nContinent = GetContinent( pMover );

	return GetPurchaseTaxRate( nContinent );
}

// Is it an item the tax rate can be applied to?
bool CTax::IsApplyPurchaseTaxRate( CMover* pMover, FLItemElem* pItemElem )
{
	if( !IsApplyTaxRate( pMover, pItemElem ) )
		return false;

	if( pMover->IsNPC() )	{
		LPCHARACTER lpChar = pMover->GetCharacter();
		if( lpChar->m_bIgnorePurchaseTax )
			return false;
	}
	return true;
}

bool CTax::IsApplySalesTaxRate( CMover* pMover, FLItemElem* pItemElem )
{
	return IsApplyTaxRate( pMover, pItemElem );
}


bool CTax::IsApplyTaxRate( CMover* pMover, FLItemElem* pItemElem )
{
	if( !CContinent::IsValidObj( pMover ) || GetContinent( pMover ) == CONT_NODATA || !pItemElem )
		return false;


	switch( pItemElem->m_dwItemId )
	{
		case ITEM_INDEX( 26456, II_SYS_SYS_SCR_PERIN ) :			// Penya
		case ITEM_INDEX( 26460, II_CHP_RED ) :					// Red Chip
		case ITEM_INDEX( 26461, II_SYS_SYS_SCR_AWAKE ) :			// Scroll of Awakening
		case ITEM_INDEX( 20024, II_SYS_SYS_SCR_PETAWAKE ) :		// Rear Pet Scroll of Awakening
			return false;
	}

	return true;
}

#endif // !__DBSERVER

#ifdef __DBSERVER
// The tax settings (Tax/Tax.toml). A file that does not load or a bad value is logged and asserts, as the old script did.
void CTax::LoadScript()
{
	const char szFile[]	= "Tax/Tax.toml";

	FLToml kToml;
	bool bOk = kToml.Load( szFile );
	if( bOk )
	{
		const char* const aszNeed[] = { "min_rate", "max_rate", "secret_room_rate", "lord_rate", "admission_secret_room_rate", "admission_lord_rate",
			"db_save_count", "pay", "rate_change" };
		for( const char* szKey : aszNeed )
			kToml.Need( szKey );

		m_nMinTaxRate				= kToml.Int( "min_rate" );
		m_nMaxTaxRate				= kToml.Int( "max_rate" );
		m_nTaxSecretRoomRate		= kToml.Int( "secret_room_rate" );
		m_nTaxLordRate				= kToml.Int( "lord_rate" );
		m_nAdmissionSecretRoomRate	= kToml.Int( "admission_secret_room_rate" );
		m_nAdmissionLordRate		= kToml.Int( "admission_lord_rate" );
		m_nDBSaveCount				= kToml.Int( "db_save_count", 1 );
		if( m_nDBSaveCount < 1 )
			m_nDBSaveCount = 1;

		for( int nItem : kToml.Symbols( "occupation_shop_items", "II_" ) )
			m_vecdwOccupationShopItem.push_back( static_cast<DWORD>( nItem ) );

		if( kToml.Has( "pay" ) )
			bOk = m_kPayTime.Read( kToml.Table( "pay" ), szFile, true ) && bOk;
		if( kToml.Has( "rate_change" ) )
			bOk = m_kChangeTime.Read( kToml.Table( "rate_change" ), szFile ) && bOk;

		kToml.ReportUnused();
		bOk = kToml.Ok() && bOk;
	}
	if( bOk == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD THE TAX SETTINGS. FILE_NAME:(%s) ]" ), szFile );
		FLASSERT(0);
	}

	LoadTaxInfo( DPID_ALLPLAYERS );
}

std::string CTax::DateText( time_t t )
{
	tm kTime = {};
	localtime_s( &kTime, &t );
	char szDate[ 32 ] = { 0, };
	strftime( szDate, _countof( szDate ), "%Y%m%d%H%M", &kTime );
	return szDate;
}

// Is it time to apply the next tax rates? At the change time itself, or once the first change time on a day after the
// last change (strChangedDate) has passed (a change missed while the server was down). Same answers as the old
// Lua/Func/TaxFunc.lua CheckChangeTime. A date that is not one (not loaded yet) only lets the change time itself through
// (the old script stopped the server).
bool CTax::IsChangeTime( const std::string& strChangedDate, time_t tNow, std::string& rstrNowDate ) const
{
	rstrNowDate = DateText( tNow );
	if( m_kChangeTime.IsNowMinute( tNow ) )
		return true;

	int nYear = 0, nMonth = 0, nDay = 0;
	if( strChangedDate.size() < 8 || sscanf_s( strChangedDate.substr( 0, 8 ).c_str(), "%4d%2d%2d", &nYear, &nMonth, &nDay ) != 3 )
		return false;
	const time_t tNext = m_kChangeTime.NextAfterDate( nYear, nMonth, nDay );
	if( tNext == static_cast<time_t>( -1 ) )
		return false;

	return _atoi64( rstrNowDate.c_str() ) >= _atoi64( DateText( tNext ).c_str() );
}

void CTax::CheckChangeTime( BOOL bPay, BOOL bGameMaster )
{
	// Check the tax rate change time and change the tax rate.
	// If bPay is FALSE, payment has not been made, so pay out before the change.
	// bGameMaster defaults to FALSE, but if a GM forces the next tax rate to apply, it changes regardless of time.

	// If it is a week when the lord is elected (once every 2 weeks)...
	IElection* pElection	= CTLord::Instance()->GetElection();
	if( pElection->GetState() == IElection::eVote ) // In voting state
		return;	// The lord has not been elected yet, so check again at the next TimeOut.

	std::string strNowDate;
	if( IsChangeTime( m_strChangedDate, time( NULL ), strNowDate ) || bGameMaster )		// If it is time for the tax rate to change...
	{
		// If payment was not made due to a reason such as a server crash, pay out first.
		if( !bPay )
			m_taxDBController.PostRequest( QUERY_TAX_PAY, 0, 0, 0 );

		// Set the current or newly elected lord.
		m_taxDBController.PostRequest( QUERY_TAX_SETNEXT_LORD, 0, 0, CTLord::Instance()->Get() );

		// Set the change time to the current time and apply the changed tax rate.
		m_strChangedDate = strNowDate;
		m_taxDBController.PostRequest( QUERY_TAX_CHANGENEXT, 0, 0, 0 );
	}
}

void CTax::SetChangeNextTax()	// Apply the tax rate to be changed
{
	//Includes both the occupying guild of each continent (CONT_continent) and the lord (CONT_ALL).
	for( TAXINFOMAP::iterator it=m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
	{
		__TAXINFO* taxInfo = it->second;
		taxInfo->dwCurrPlayerID = taxInfo->dwNextPlayerID;
		taxInfo->dwNextPlayerID = NULL_ID; // Reset for next week

		if( taxInfo->bSetTaxRate )
		{
			if( it->first != CONT_ALL )		// The lord is unrelated to the tax rate.
			{
				taxInfo->mapTaxDetail.find( TAX_SALES )->second->nTaxRate = taxInfo->mapTaxDetail.find( TAX_SALES )->second->nNextTaxRate;
				taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nTaxRate = taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nNextTaxRate;
			}
		}
		else	// If the tax rate was not changed, set it to the default tax rate.
		{
			taxInfo->bSetTaxRate = TRUE;	// Treat it as set so the tax rate setting window no longer pops up.
			if( it->first != CONT_ALL )		// The lord is unrelated to the tax rate.
			{
				taxInfo->mapTaxDetail.find( TAX_SALES )->second->nTaxRate = m_nMinTaxRate;
				taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nTaxRate = m_nMinTaxRate;
			}
		}

		// Reset all taxes.
		for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
		{
			__TAXDETAIL* taxDetail = it2->second;
			taxDetail->nNextTaxRate = 0;
			taxDetail->nTaxCount = 0;
			taxDetail->nTaxPerin = 0;
			taxDetail->nTaxGold = 0;
		}
	}
}

void	CTax::SetUpdateTaxRate( const int nTaxRate )
{
#ifdef __INTERNALSERVER
	for( TAXINFOMAP::iterator it=m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
	{
		__TAXINFO* taxInfo = it->second;

		taxInfo->mapTaxDetail.find( TAX_SALES )->second->nTaxRate		= nTaxRate;
		taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nTaxRate	= nTaxRate;

		for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
		{
			__TAXDETAIL* taxDetail = it2->second;
			taxDetail->nNextTaxRate = 0;
			taxDetail->nTaxCount = 0;
			taxDetail->nTaxPerin = 0;
			taxDetail->nTaxGold = 0;
		}
	}

	CDPTrans::GetInstance()->SendTaxInfo( DPID_ALLPLAYERS, TRUE, TRUE );
#else
	UNREFERENCED_PARAMETER( nTaxRate );
#endif // __INTERNALSERVER
}

BOOL CTax::CheckPayTime()	// Send the day's tax income by mail.
{
	// Check payout time -	The payout time must match "hour:minute" exactly. (It can easily fail due to a server crash, etc.)
	//					If the payout was missed because the time passed, check again the next day and pay it together.
	//					If it is time to change to the next tax rate, refer to bPay and if FALSE, pay out before the change.
	BOOL bPay = FALSE;
	if( m_kPayTime.IsNowMinute( time( NULL ) ) )
	{
		bPay = TRUE;
		m_taxDBController.PostRequest( QUERY_TAX_PAY, 0, 0, 0 );
	}

	return bPay;
}

float CTax::GetEarningRate( BYTE nCont, BYTE nTaxKind )	// Profit rate of the lord and the occupying guild for each tax
{
	int nEarningRate = 0;
	switch( nTaxKind )
	{
	case TAX_ADMISSION :	// Entrance fee
		if( nCont == CONT_ALL )		// If lord
			nEarningRate = m_nAdmissionLordRate;
		else
			nEarningRate = m_nAdmissionSecretRoomRate;
		break;

	default :
		if( nCont == CONT_ALL )		// If lord
			nEarningRate = m_nTaxLordRate;
		else
			nEarningRate = m_nTaxSecretRoomRate;
		break;
	}

	return static_cast<float>(nEarningRate) * 0.1f * 0.1f;
}

void CTax::LoadTaxInfo( DWORD dpId )
{
	m_taxDBController.PostRequest( QUERY_TAX_LOAD, 0, 0, dpId );
}
#endif // __DBSERVER

void CTax::SetNextSecretRoomGuild( BYTE nCont, DWORD dwGuildId )	// Set next week's occupying guild
{
#ifdef __WORLDSERVER
	g_dpDBClient.SendSecretRoomWinGuild( nCont, dwGuildId );
#endif // __WORLDSERVER

#ifdef __DBSERVER
	__TAXINFO* taxInfo = GetTaxInfo( nCont );
	if( !taxInfo )
		return;

	if( dwGuildId == NULL_ID )	// If there is no occupying guild, treat the tax rate as set.
		taxInfo->bSetTaxRate = TRUE;
	else
		taxInfo->bSetTaxRate = FALSE;
	// Register next ID and reset tax rate
	taxInfo->dwNextPlayerID = dwGuildId;
	for( TAXDETAILMAP::iterator it=taxInfo->mapTaxDetail.begin(); it!=taxInfo->mapTaxDetail.end(); it++ )
		it->second->nNextTaxRate = 0;
#endif // __DBSERVER
}

void CTax::SetNextLord( DWORD dwIdPlayer )	// Set next lord
{
#ifdef __WORLDSERVER
	g_dpDBClient.SendLord( dwIdPlayer );
#endif // __WORLDSERVER

#ifdef __DBSERVER
	__TAXINFO* taxInfo = GetTaxInfo( CONT_ALL );
	if( !taxInfo )
		return;

	taxInfo->bSetTaxRate = TRUE;
	// Register next ID and reset tax rate
	taxInfo->dwNextPlayerID = dwIdPlayer;
	for( TAXDETAILMAP::iterator it=taxInfo->mapTaxDetail.begin(); it!=taxInfo->mapTaxDetail.end(); it++ )
		it->second->nNextTaxRate = 0; // The tax rate is meaningless for the lord, but reset it...
#endif // __DBSERVER
}

void CTax::SetNextTaxRate( BYTE nCont, int nSalesTaxRate, int nPurchaseTaxRate )	// Apply the next tax rate.
{
#ifdef __WORLDSERVER
	if( nSalesTaxRate < m_nMinTaxRate || nSalesTaxRate > m_nMaxTaxRate
		|| nPurchaseTaxRate < m_nMinTaxRate || nPurchaseTaxRate > m_nMaxTaxRate )
		return;	// If outside the min/max range, just return...

	g_dpDBClient.SendTaxRate( nCont, nSalesTaxRate, nPurchaseTaxRate );
#endif // __WORLDSERVER
#ifdef __DBSERVER
	__TAXINFO* taxInfo = GetTaxInfo( nCont );
	if( !taxInfo )
		return;

	taxInfo->bSetTaxRate = TRUE;
	taxInfo->mapTaxDetail.find( TAX_SALES )->second->nNextTaxRate = nSalesTaxRate;
	taxInfo->mapTaxDetail.find( TAX_PURCHASE )->second->nNextTaxRate = nPurchaseTaxRate;
#endif // __DBSERVER
}

void CTax::SetApplyTaxRateNow()		// When changing the tax rate with a GM command
{
#ifdef __WORLDSERVER
	g_dpDBClient.SendApplyTaxRateNow();
#endif // __WORLDSERVER
#ifdef __DBSERVER
	CheckChangeTime( FALSE, TRUE );	// FALSE - not paid out yet, TRUE - force tax rate change by GM command.
#endif // __DBSERVER
}

void	CTax::UpdateTaxRate( const int nTaxRate )
{
#ifdef __WORLDSERVER
	g_dpDBClient.SendUpdateTaxRate( nTaxRate );
#endif // __WORLDSERVER

#ifdef __DBSERVER
	SetUpdateTaxRate( nTaxRate );
#endif // __DBSERVER
}

void CTax::Serialize( CAr & ar )	// Send all information needed for the tax rate.
{
	if( ar.IsStoring() )
	{
		ar << m_mapTaxInfo.size();
		for( TAXINFOMAP::iterator it=m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
		{
			__TAXINFO* taxInfo = it->second;
			ar << it->first;

			ar << taxInfo->dwCurrPlayerID;
#ifdef __DBSERVER
			ar << taxInfo->bSetTaxRate;
			ar << taxInfo->dwNextPlayerID;
#endif // __DBSERVER
			ar << taxInfo->mapTaxDetail.size();
			for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
			{
				__TAXDETAIL* taxDetail = it2->second;
				ar << it2->first;

				ar << taxDetail->nTaxRate;
			}
		}
	}
	else
	{
		int nSize, nSize2;
		BYTE nCont, nTaxKind;

		ar >> nSize;
		for( int i=0; i<nSize; i++ )
		{
			ar >> nCont;
			__TAXINFO* taxInfo = GetTaxInfo( nCont );
			ar >> taxInfo->dwCurrPlayerID;
#ifdef __WORLDSERVER
			ar >> taxInfo->bSetTaxRate;
			ar >> taxInfo->dwNextPlayerID;
#endif // __WORLDSERVER
			ar >> nSize2;
			for( int j=0; j<nSize2; j++ )
			{
				ar >> nTaxKind;
				__TAXDETAIL* taxDetail = taxInfo->mapTaxDetail.find( nTaxKind )->second;

				ar >> taxDetail->nTaxRate;
			}
		}
	}
}

BOOL CTax::AddTax( BYTE nCont, int nTax, BYTE nTaxKind )	// Accumulate taxes for sales, purchases, and entrance fees.
{
	BOOL bUpdateToDB = FALSE;
#ifdef __WORLDSERVER
	g_dpDBClient.SendAddTax( nCont, nTax, nTaxKind );
#endif // __WORLDSERVER

#ifdef __DBSERVER
	for( TAXINFOMAP::iterator it=m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
	{
		if( it->first == CONT_ALL || it->first == nCont )
		{
			__TAXINFO* taxInfo = GetTaxInfo( it->first );
			if( !taxInfo || taxInfo->dwCurrPlayerID == NULL_ID )
				continue;
			if( taxInfo->mapTaxDetail.find( nTaxKind ) == taxInfo->mapTaxDetail.end() )
				continue;

			__TAXDETAIL* taxDetail = taxInfo->mapTaxDetail.find( nTaxKind )->second;
			if( taxDetail )
			{
				taxDetail->nTaxCount++;
				taxDetail->nTaxGold += static_cast<int>( static_cast<float>(nTax) * GetEarningRate( nCont, nTaxKind ) );
				int nTaxTemp = taxDetail->nTaxGold;
				if( nTaxTemp >= 100000000 )
				{
					taxDetail->nTaxPerin += nTaxTemp/PERIN_VALUE;
					taxDetail->nTaxGold = nTaxTemp%PERIN_VALUE;
				}
				// Do not save to DB until m_nDBSaveCount entries are filled.
				if( (taxDetail->nTaxCount % m_nDBSaveCount) == 0 )
					bUpdateToDB = TRUE;
			}
		}
	}
#endif // __DBSERVER
	return bUpdateToDB;
}

#ifdef __WORLDSERVER
void CTax::SendSetTaxRateOpenWnd( BYTE nCont, DWORD dwGuildId )		// Have the occupying guild open the tax rate info window.
{
	CGuild* pGuild = g_GuildMng.GetGuild( dwGuildId );
	if( pGuild )
	{
		FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
		if( IsValidObj( pUserTemp ) )
			pUserTemp->AddTaxSetTaxRateOpenWnd( nCont );
	}
}

void CTax::SendNoSetTaxRateOpenWnd( FLWSUser* pUser )	// If the tax rate was not set, open the tax rate setting window on login...
{
	CGuild* pGuild = pUser->GetGuild();
	if( pGuild )
	{
		for( TAXINFOMAP::iterator it=m_mapTaxInfo.begin(); it!=m_mapTaxInfo.end(); it++ )
		{
			if( it->first != CONT_ALL && it->second->dwNextPlayerID == pGuild->GetGuildId()
				&& !it->second->bSetTaxRate && pGuild->IsMaster( pUser->m_idPlayer ) )
			{
				pUser->AddTaxSetTaxRateOpenWnd( it->first );
				return;
			}
		}
	}
}

BOOL CTax::IsOccupationGuildMember( CMover* pMover )
{
	if( GetContinent( pMover ) == CONT_NODATA )
		return FALSE;

	__TAXINFO* pTaxInfo = GetTaxInfo( GetContinent( pMover ) );
	if( pTaxInfo && pTaxInfo->dwCurrPlayerID == pMover->m_idGuild )
		return TRUE;

	return FALSE;
}

BOOL CTax::IsOccupationShopItem( DWORD dwItemId )
{
	for( size_t i=0; i<m_vecdwOccupationShopItem.size(); i++ )
	{
		if( m_vecdwOccupationShopItem[i] == dwItemId )
			return TRUE;
	}

	return FALSE;
}
#endif // __WORLDSERVER


#ifdef __DBSERVER
///////////////////////////////////////////////////////////////////////
///// CTaxDBController ////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
CTaxDBController::CTaxDBController( void )
:
	m_nTimes( 0 ),
	m_bLoadTaxInfo( FALSE )
{
}

CTaxDBController::~CTaxDBController( void )
{
}

void CTaxDBController::Handler( LPDB_OVERLAPPED_PLUS pov, ULONG_PTR dwCompletionKey )
{
	switch( pov->nQueryMode )
	{
		case QUERY_TAX_LOAD :
			{
				if( !m_bLoadTaxInfo )	// Load from DB only once...
				{
					LoadTaxInfo();
					m_bLoadTaxInfo = TRUE;
				}
				CDPTrans::GetInstance()->SendTaxInfo( dwCompletionKey, TRUE );
			}
			break;

		case QUERY_TAX_PAY :
			{
				PayTaxToPost();
				UpdateAllToDB(); // Save the tax info of all continents.
			}
			break;

		case QUERY_TAX_CHANGENEXT :
			{
				CTax::GetInstance()->SetChangeNextTax();
				CDPTrans::GetInstance()->SendTaxInfo( DPID_ALLPLAYERS, FALSE, TRUE ); // Send to WorldServer
				InsertToDB();		// Add the changed info to the DB
			}
			break;


		case QUERY_TAX_SETNEXT_SECRETROOMWINGUILD :
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				BYTE nCont;
				DWORD dwGuildId;
				ar >> nCont >> dwGuildId;
				CTax::GetInstance()->SetNextSecretRoomGuild( nCont, dwGuildId );
				CDPTrans::GetInstance()->SendTaxInfo( DPID_ALLPLAYERS );
				UpdateToDB( nCont );
			}
			break;

		case QUERY_TAX_SETNEXT_LORD :
			{
				if( dwCompletionKey == 0 )
				{
					CAr ar( pov->lpBuf, pov->uBufSize );
					DWORD dwIdPlayer;
					ar >> dwIdPlayer;
					CTax::GetInstance()->SetNextLord( dwIdPlayer );
				}
				else
					CTax::GetInstance()->SetNextLord( dwCompletionKey );

				CDPTrans::GetInstance()->SendTaxInfo( DPID_ALLPLAYERS );
				UpdateToDB( CONT_ALL );
			}
			break;

		case QUERY_TAX_SETNEXT_TAXRATE :
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				BYTE nCont;
				int nSalesTaxRate, nPurchaseTaxRate;
				ar >> nCont;
				ar >> nSalesTaxRate >> nPurchaseTaxRate;
				CTax::GetInstance()->SetNextTaxRate( nCont, nSalesTaxRate, nPurchaseTaxRate );
				CDPTrans::GetInstance()->SendTaxInfo( DPID_ALLPLAYERS );
				UpdateToDB( nCont );
			}
			break;

		case QUERY_TAX_ADDTAX :
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				BYTE nCont, nTaxKind;
				int nTax;
				ar >> nCont >> nTax >> nTaxKind;
				if( CTax::GetInstance()->AddTax( nCont, nTax, nTaxKind ) )
				{
					UpdateAllToDB();
				}
			}
			break;
	}	// switch
}

void CTaxDBController::OnTimer()
{
	BOOL bPay = CTax::GetInstance()->CheckPayTime();
	CTax::GetInstance()->CheckChangeTime( bPay );
}

void CTaxDBController::PayTaxToPost()
{
	CTax* tax = CTax::GetInstance();
	CQuery* pQuery = GetQueryObject();
	for( TAXINFOMAP::iterator it=tax->m_mapTaxInfo.begin(); it!=tax->m_mapTaxInfo.end(); it++ )
	{
		__TAXINFO* taxInfo = it->second;

		DWORD dwReceiverID = taxInfo->dwCurrPlayerID;

		if( ( it->first != CONT_ALL ) && ( dwReceiverID != NULL_ID ) )
		{
			char szQuery[MAX_QUERY_SIZE] = {0,};
			FLSPrintf( szQuery, _countof( szQuery ), "TAX_INFO_STR 'S3', '%02d', 0, 0, '%07d', '0', 0, '0'", g_appInfo.dwSys, dwReceiverID );
			if( pQuery->Exec( szQuery ) )
			{
				if( pQuery->Fetch() )
					dwReceiverID = static_cast<DWORD>( pQuery->GetInt( "m_idPlayer" ) <= CQuery::CQUERYNULL ? NULL_ID : pQuery->GetInt( "m_idPlayer" ) );
				else
					dwReceiverID = NULL_ID;
			}
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery );
				dwReceiverID = NULL_ID;
			}
		}

		if( dwReceiverID == NULL_ID )
			continue;

		TCHAR szMailTitle[MAX_MAILTITLE]	= { 0, };
		TCHAR szMailText[MAX_MAILTEXT]		= { 0, };

		FLItemElem kItemElem;

		for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
		{
			kItemElem.Empty();

			__TAXDETAIL* taxDetail = it2->second;

			switch( it2->first )
			{
			case TAX_SALES :
				FLSPrintf( szMailTitle, _countof( szMailTitle ), prj.GetText(TID_GAME_TAX_PAY_SALES_TITLE),
					(LPCTSTR)( CContinent::GetInstance()->GetContinentName(it->first) ) );
				break;
			case TAX_PURCHASE :
				FLSPrintf( szMailTitle, _countof( szMailTitle ), prj.GetText(TID_GAME_TAX_PAY_PURCHASE_TITLE),
					(LPCTSTR)( CContinent::GetInstance()->GetContinentName(it->first) ) );
				break;
			case TAX_ADMISSION :
				FLSPrintf( szMailTitle, _countof( szMailTitle ), prj.GetText(TID_GAME_TAX_PAY_ADMISSION_TITLE),
					(LPCTSTR)( CContinent::GetInstance()->GetContinentName(it->first) ) );
				break;
			} // switch
			char strDate[100]={0,};
			CTime cTime = CTime::GetCurrentTime() - CTimeSpan( 1, 0, 0, 0 );
			FLSPrintf( strDate, _countof( strDate ), prj.GetText( TID_GAME_TAX_PAY_DATE ), cTime.GetYear(), cTime.GetMonth(), cTime.GetDay() );
			FLSPrintf( szMailText, _countof( szMailText ), prj.GetText( TID_GAME_TAX_PAY_INFO ), strDate, taxDetail->nTaxCount, taxDetail->nTaxPerin, taxDetail->nTaxGold );

			if( taxDetail->nTaxPerin )
			{
				kItemElem.m_dwItemId	= ITEM_INDEX( 26456, II_SYS_SYS_SCR_PERIN );
				kItemElem.m_nItemNum	= taxDetail->nTaxPerin;
				kItemElem.SetSerialNumber();
			}

			CDbManager::PostMail( *pQuery, dwReceiverID, 0, kItemElem, taxDetail->nTaxGold, szMailTitle, szMailText );

			taxDetail->nTaxCount = 0;
			taxDetail->nTaxGold = 0;
			taxDetail->nTaxPerin = 0;
		} // for it2
	}	// for it
}


void CTaxDBController::LoadTaxInfo()
{
	CTax* tax = CTax::GetInstance();
	CQuery* pQuery = GetQueryObject();

	char szQuery[MAX_QUERY_SIZE] = {0,};
	// Get index
	FLSPrintf( szQuery, _countof( szQuery ), "TAX_INFO_STR 'S1', '%02d', 0, 0, '0', '0', 0, '0'", g_appInfo.dwSys );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
	if( pQuery->Fetch() )
		m_nTimes = pQuery->GetInt( "nTimes" );

	if( m_nTimes <= 0 ) // If nothing is saved in the DB
	{
		// Get the current time.
		tax->m_strChangedDate = CTax::DateText( time( NULL ) );

		InsertToDB();	// Insert a dummy value (initial value).
		return;
	}

	for( TAXINFOMAP::iterator it=tax->m_mapTaxInfo.begin(); it!=tax->m_mapTaxInfo.end(); it++ )
	{
		// If there are rows saved in the DB, read the info.
		BYTE nContinent = it->first;
		__TAXINFO* taxInfo = it->second;

		FLSPrintf( szQuery, _countof( szQuery ), "TAX_INFO_STR 'S2', '%02d', %d, %d, '0', '0', 0, '0'", g_appInfo.dwSys, m_nTimes, nContinent );
		if( pQuery->Exec( szQuery ) == FALSE )
		{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
		while( pQuery->Fetch() )
		{
			taxInfo->dwCurrPlayerID = static_cast<DWORD>( pQuery->GetInt( "dwID" ) );
			if( taxInfo->dwCurrPlayerID == 0 ) taxInfo->dwCurrPlayerID = NULL_ID;
			taxInfo->dwNextPlayerID = static_cast<DWORD>( pQuery->GetInt( "dwNextID" ) );
			if( taxInfo->dwNextPlayerID == 0 ) taxInfo->dwNextPlayerID = NULL_ID;
			taxInfo->bSetTaxRate = static_cast<BOOL>( pQuery->GetInt( "bSetTaxRate" ) );
			char szDate[16] = {0,}; pQuery->GetStr( "change_time", szDate, _countof( szDate ) );
			tax->m_strChangedDate = szDate;
		}

		// Detailed info
		FLSPrintf( szQuery, _countof( szQuery ), "TAX_DETAIL_STR 'S2', '%02d', %d, %d, 0, 0, 0, 0, 0, 0", g_appInfo.dwSys, m_nTimes, nContinent );
		if( pQuery->Exec( szQuery ) == FALSE )
		{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
		while( pQuery->Fetch() )
		{
			BYTE nTaxKind = static_cast<BYTE>( pQuery->GetInt( "nTaxKind" ) );
			if( taxInfo->mapTaxDetail.find(nTaxKind) == taxInfo->mapTaxDetail.end() )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "taxDetail is wrong, nContinent = %d, nTaxKind = %d" ), nContinent, nTaxKind );
				return;
			}

			__TAXDETAIL* taxDetail = taxInfo->mapTaxDetail.find(nTaxKind)->second;
			taxDetail->nTaxRate = pQuery->GetInt( "nTaxRate" );
			taxDetail->nTaxCount = pQuery->GetInt( "nTaxCount" );
			taxDetail->nTaxGold = pQuery->GetInt( "nTaxGold" );
			taxDetail->nTaxPerin = pQuery->GetInt( "nTaxPerin" );
			taxDetail->nNextTaxRate = pQuery->GetInt( "nNextTaxRate" );
		}
	}
}


void CTaxDBController::InsertToDB()
{
	CQuery* pQuery = GetQueryObject();

	char szQuery[MAX_QUERY_SIZE] = {0,};

	m_nTimes++;
	CTax* pTax = CTax::GetInstance();
	for( TAXINFOMAP::iterator it=pTax->m_mapTaxInfo.begin(); it!=pTax->m_mapTaxInfo.end(); it++ )
	{
		__TAXINFO* taxInfo = it->second;
		DWORD dwTempId = 0, dwTempNextId = 0;
		if( taxInfo->dwCurrPlayerID != NULL_ID ) dwTempId = taxInfo->dwCurrPlayerID;
		if( taxInfo->dwNextPlayerID != NULL_ID ) dwTempNextId = taxInfo->dwNextPlayerID;
		FLSPrintf( szQuery, _countof( szQuery ), "TAX_INFO_STR 'I1', '%02d', %d, %d, '%07d', '%07d', %d, '%s'",
				g_appInfo.dwSys, m_nTimes, it->first, dwTempId, dwTempNextId, taxInfo->bSetTaxRate, pTax->m_strChangedDate.c_str() );
		if( pQuery->Exec( szQuery ) == FALSE )
		{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }

		for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
		{
			__TAXDETAIL* taxDetail = it2->second;
			FLSPrintf( szQuery, _countof( szQuery ), "TAX_DETAIL_STR 'I1', '%02d', %d, %d, %d, %d, %d, %d, %d, %d",
					g_appInfo.dwSys, m_nTimes, it->first, it2->first, taxDetail->nTaxRate, taxDetail->nTaxCount,
					taxDetail->nTaxGold, taxDetail->nTaxPerin, taxDetail->nNextTaxRate );
			if( pQuery->Exec( szQuery ) == FALSE )
			{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
		}
	}
}

void CTaxDBController::UpdateToDB( BYTE nContinent )
{
	CQuery* pQuery = GetQueryObject();

	char szQuery[MAX_QUERY_SIZE] = {0,};

	__TAXINFO* taxInfo = CTax::GetInstance()->GetTaxInfo( nContinent );
	if( !taxInfo )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "taxInfo is NULL, nContinent = %x" ), nContinent );
		return;
	}

	DWORD dwTempId = 0, dwTempNextId = 0;
	if( taxInfo->dwCurrPlayerID != NULL_ID ) dwTempId = taxInfo->dwCurrPlayerID;
	if( taxInfo->dwNextPlayerID != NULL_ID ) dwTempNextId = taxInfo->dwNextPlayerID;
	FLSPrintf( szQuery, _countof( szQuery ), "TAX_INFO_STR 'U1', '%02d', %d, %d, '%07d', '%07d', %d, '0'",
		g_appInfo.dwSys, m_nTimes, nContinent, dwTempId, dwTempNextId, taxInfo->bSetTaxRate );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }

	for( TAXDETAILMAP::iterator it2=taxInfo->mapTaxDetail.begin(); it2!=taxInfo->mapTaxDetail.end(); it2++ )
	{
		__TAXDETAIL* taxDetail = it2->second;
		FLSPrintf( szQuery, _countof( szQuery ), "TAX_DETAIL_STR 'U1', '%02d', %d, %d, %d, %d, %d, %d, %d, %d",
			g_appInfo.dwSys, m_nTimes, nContinent, it2->first, taxDetail->nTaxRate, taxDetail->nTaxCount,
			taxDetail->nTaxGold, taxDetail->nTaxPerin, taxDetail->nNextTaxRate );
		if( pQuery->Exec( szQuery ) == FALSE )
		{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
	}
}

void CTaxDBController::UpdateAllToDB()
{
	CTax* tax = CTax::GetInstance();
	for( TAXINFOMAP::iterator it=tax->m_mapTaxInfo.begin(); it!=tax->m_mapTaxInfo.end(); it++ )
		UpdateToDB( it->first );
}
#endif // __DBSERVER
