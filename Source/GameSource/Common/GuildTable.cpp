#include "StdAfx.h"
#include "guild.h"
#include "FLTable.h"

// the guild level table: PXP contributions, penya and max members per guild level (row 0 = level 1)
BOOL CGuildTable::Load( const char* szFile )
{
	FLTable kTable;
	if( kTable.Load( szFile, { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "pxp", FLColumn::UINT }, { "penya", FLColumn::UINT }, { "max_members", FLColumn::INT } } ) == false )
		return FALSE;

	int i	= 0;
	for( const FLRow& kRow : kTable )
	{
		if( i >= MAX_GUILD_LEVEL || kRow.Int( "index" ) != i )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: index %d is not %d, or more than %d guild levels ]" ), szFile, (int)kRow.Index() + 1, kRow.Int( "index" ), i, MAX_GUILD_LEVEL );
			return FALSE;
		}
		m_table[ i ].dwPxpCount	= kRow.UInt( "pxp" );
		m_table[ i ].dwPenya	= kRow.UInt( "penya" );
		m_table[ i ].nMaxMember	= static_cast< WORD >( kRow.Int( "max_members" ) );
		++i;
	}
	m_nCount	= i;

	return TRUE;
}
