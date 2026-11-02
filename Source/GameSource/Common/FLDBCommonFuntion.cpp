#include "StdAfx.h"

#include "FLDBCommonFuntion.h"

#include "playerdata.h"

void MakeItemLogInfo( LogItemInfo & o_info, const char * pszAction, const char * pszSender, const char * pszRecver
					 , const u_long uSenderID, const u_long uRecverID
					 , const DWORD dwWorldID, FLItemElem & kItemElem, const int nItemNum, const int nPayedGold, const int nPay )
{
	if( pszAction != NULL )
		FLStrcpy( o_info.Action, _countof( o_info.Action ), pszAction );
	if( pszSender != NULL )
		FLStrcpy( o_info.SendName, _countof( o_info.SendName ), pszSender );
	if( pszRecver != NULL )
		FLStrcpy( o_info.RecvName, _countof( o_info.RecvName ), pszRecver );

	o_info.WorldId			= dwWorldID;
	o_info.Gold				= nPayedGold + nPay;
	o_info.Gold2			= nPayedGold;

	o_info.idSendPlayer		= uSenderID;
	o_info.idRecvPlayer		= uRecverID;


	if( kItemElem.IsEmpty() == FALSE )
	{
		o_info.kLogItem.CopyItemInfo( kItemElem );

		o_info.kLogItem.nQuantity	= ( nItemNum <= 0 ) ? kItemElem.m_nItemNum : nItemNum;
		
// 
// 
// 		// mirchang_100514 TransformVisPet_Log
// 
// 
	}


	// Correction
}
