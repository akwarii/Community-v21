#pragma once

//sun: 12, Tax
#include "Continent.h"

#define TAX_SALES		(BYTE)0	// Sales tax
#define	TAX_PURCHASE	(BYTE)1 // Purchase tax
#define	TAX_ADMISSION	(BYTE)2 // Entrance fee (Heavenly Tower)

#ifdef __DBSERVER
#include "../DatabaseServer/dbcontroller.h"
#include "FLWeeklySchedule.h"

enum {	QUERY_TAX_LOAD,
		QUERY_TAX_PAY,
		QUERY_TAX_CHANGENEXT,
		QUERY_TAX_SETNEXT_SECRETROOMWINGUILD,
		QUERY_TAX_SETNEXT_LORD,
		QUERY_TAX_SETNEXT_TAXRATE,
		QUERY_TAX_ADDTAX,
};

class CTaxDBController : public CDbController
{
public:
	CTaxDBController(void);
	~CTaxDBController(void);

	virtual	void	Handler( LPDB_OVERLAPPED_PLUS pov, DWORD dwCompletionKey );
	virtual void	OnTimer();

private:
	void PayTaxToPost();	// Send the day's tax income by mail.
	void LoadTaxInfo();		// Load the tax info saved in the DB and send to the world server
	void InsertToDB();		// Add the changed info to the DB
	void UpdateToDB( BYTE nContinent ); // Save the tax info of the continent
	void UpdateAllToDB();

	int m_nTimes;			// Round
	BOOL m_bLoadTaxInfo;		// Was it loaded from the DB?
};
#endif // __DBSERVER


struct __TAXDETAIL
{
	int nTaxRate;
#ifdef __DBSERVER
	int nTaxCount;
	int	nTaxGold;
	int nTaxPerin;
	int	nNextTaxRate;
#endif // __DBSERVER
	__TAXDETAIL()
	{
		nTaxRate = 0;
#ifdef __DBSERVER
		nTaxCount = 0;
		nTaxGold = 0;
		nTaxPerin = 0;
		nNextTaxRate = 0;
#endif // __DBSERVER
	}
};
typedef std::map<BYTE, __TAXDETAIL*> TAXDETAILMAP;

struct __TAXINFO
{
	DWORD			dwCurrPlayerID;
	BOOL			bSetTaxRate;
	TAXDETAILMAP	mapTaxDetail;
	DWORD			dwNextPlayerID;

	__TAXINFO()
	{
		dwCurrPlayerID	= NULL_ID;
		bSetTaxRate		= TRUE;
		mapTaxDetail.insert(std::make_pair( TAX_SALES, new __TAXDETAIL ) );			// Purchase tax is the default
		mapTaxDetail.insert(std::make_pair( TAX_PURCHASE, new __TAXDETAIL ) );		// Sales tax is the default
		dwNextPlayerID	= NULL_ID;
	}
};
typedef std::map<BYTE, __TAXINFO*> TAXINFOMAP;


class CTax
{
public:
	CTax(void);
	~CTax(void);

	static CTax* GetInstance( void );
	void Serialize( CAr & ar );

	int m_nMinTaxRate;					// Minimum tax rate
	int m_nMaxTaxRate;					// Maximum tax rate

	TAXINFOMAP m_mapTaxInfo;	// Occupying guild tax rate info and tax income for each continent

	__TAXINFO* GetTaxInfo( BYTE nContinent );
	void SetNextSecretRoomGuild( BYTE nCont, DWORD dwGuildId );
	void SetNextLord( DWORD dwIdPlayer );
	void SetNextTaxRate( BYTE nCont, int nSalesTaxRate, int nPurchaseTaxRate );
	void SetApplyTaxRateNow();	// Force the next tax rate to apply with a GM command.

	void	UpdateTaxRate( const int nTaxRate );

	BOOL AddTax( BYTE nCont, int nTax, BYTE nTaxKind );

#ifdef __WORLDSERVER
	void SendSetTaxRateOpenWnd( BYTE nCont, DWORD dwGuildId );
	void SendNoSetTaxRateOpenWnd( FLWSUser* pUser );
#endif // __WORLDSERVER

#ifdef __DBSERVER
	void LoadScript();
	BOOL CheckPayTime();		// Check tax income payout time
	void CheckChangeTime( BOOL bPay, BOOL bGameMaster = FALSE );		// Check next tax rate change time
	bool IsChangeTime( const std::string& strChangedDate, time_t tNow, std::string& rstrNowDate ) const;	// rstrNowDate: tNow as the database stores it
	static std::string DateText( time_t t );	// "%Y%m%d%H%M" of the local time, the change date format of the database
	void SetChangeNextTax();	// Change to next tax rate
	float GetEarningRate( BYTE nCont, BYTE nTaxKind ); // Profit rate
	void LoadTaxInfo( DWORD dpId );

	void	SetUpdateTaxRate( const int nTaxRate );

	int m_nTaxSecretRoomRate;		// Secret Room occupying guild profit rate
	int m_nTaxLordRate;				// Lord tax profit rate
	int m_nAdmissionSecretRoomRate;	// Eastern occupying guild entrance fee profit rate
	int m_nAdmissionLordRate;		// Lord entrance fee profit rate
	int m_nDBSaveCount;				// Frequency of saving to DB (number of entries)

	FLWeeklyTime m_kPayTime;		// when the collected tax is mailed (Tax/Tax.toml [pay])
	FLWeeklyTime m_kChangeTime;		// when the next tax rates apply (Tax/Tax.toml [rate_change])
	CTaxDBController m_taxDBController;
	std::string	m_strChangedDate;		// Time the tax rate was last changed
#endif // __DBSERVER

#ifndef __DBSERVER
	// All pMover below are the seller. ( If the seller is an NPC, pMover is the NPC. )
	BYTE	GetContinent( CMover* pMover );
	float	GetSalesTaxRate( BYTE nContinent );
	float	GetSalesTaxRate( CMover* pMover );
	float	GetPurchaseTaxRate( BYTE nContinent );
	float	GetPurchaseTaxRate( CMover* pMover );
	bool	IsApplyPurchaseTaxRate( CMover* pMover, FLItemElem* pItemElem );
	bool	IsApplySalesTaxRate( CMover* pMover, FLItemElem* pItemElem );
private:
	bool	IsApplyTaxRate( CMover* pMover, FLItemElem* pItemElem );	// Is it an item the tax rate can be applied to?
public:
#endif // __DBSERVER

	std::vector<DWORD> m_vecdwOccupationShopItem;

#ifdef __WORLDSERVER
	BOOL IsOccupationGuildMember( CMover* pMover );
	BOOL IsOccupationShopItem( DWORD dwItemId );
#endif // __WORLDSERVER
};
