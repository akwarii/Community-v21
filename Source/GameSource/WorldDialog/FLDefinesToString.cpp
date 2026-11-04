#include "StdAfx.h"

#include "FLDefinesToString.h"

#include "FLCStyleParser.h"


FLDefinedsToString::FLDefinedsToString()
{
	load();
}

FLDefinedsToString::~FLDefinedsToString()
{

}

FLDefinedsToString & FLDefinedsToString::GetInstance()
{
	static FLDefinedsToString inst;
	return inst;
}

// Reads only those defined as numbers.
void FLDefinedsToString::load()
{
	const char* pszCDefines[] =
	{
		"Define/define.h",
		"Define/defineNeuz.h",
		"Define/defineQuest.h",
		"Define/defineJob.h",
		"Define/defineItem.h",
		"Define/defineWorld.h",
		"Define/defineItemKind.h",
		"Define/defineLanguage.h",
		"Define/defineObj.h",
		"Define/defineAttribute.h",
		"Define/defineSkill.h",
		"Define/defineText.h",
		"Define/defineSound.h",
		"Define/ResData.h",
		"Define/defineWndStyle.h",
		"Define/defineLordSkill.h"	//sun: 12, ¡¾¨¬??
		, "Define/defineHonor.h"	//sun: 13, ¢¥¨­??
#ifdef __IMPROVE_MAP_SYSTEM
		, "Define/defineContinent.h"
		, "Define/defineMapComboBoxData.h"
#endif // __IMPROVE_MAP_SYSTEM
		, "Define/defineEventArena.h"
		, "Define/defineItemGrade.h"
		, "Define/defineItemType.h"
	};

	for( size_t i = 0; i < _countof( pszCDefines ); ++i )
	{
		vector< FLCStyleReader::FLToken > v;
		FLCStyleReader reader( pszCDefines[ i ] );
		RELEASE_ASSERT( reader.Load( v ) == true );

		vector< FLCStyleReader::FLToken >::const_iterator it		= v.begin();
		vector< FLCStyleReader::FLToken >::const_iterator it_end	= v.end();
		while( it != it_end )
		{
			const FLCStyleReader::FLToken token	= FLCStyleReader::PopToken( it, it_end );
			if( ::strcmp( token.s.c_str(), "#" ) != 0 )
				continue;

			const FLCStyleReader::FLToken def	= FLCStyleReader::PopToken( it, it_end );
			if( ::strcmp( def.s.c_str(), "define" ) != 0 )
				continue;

			const FLCStyleReader::FLToken str	= FLCStyleReader::PopToken( it, it_end );
			if( str.e != FLCStyleReader::NAME_VALUE )
				continue;
			const FLCStyleReader::FLToken value	= FLCStyleReader::GetToken( it, it_end );
			if( value.e != FLCStyleReader::NUMBERIC_VALUE )
				continue;

			FLCStyleReader::PopToken( it, it_end );

			if (!m_mapDefineds.insert(make_pair(str.s, std::stoul(value.s))).second)
				FLERROR_LOG( PROGRAM_NAME, _T( "[ DUPLICATE DEFINE : (%s) (%s) ]" ), str.s.c_str(), value.s.c_str() );
		}
	}
}

bool FLDefinedsToString::GetInt( int & o_int, const char * pszStr )
{
	map< string, int >::const_iterator it = m_mapDefineds.find( pszStr );
	if( it == m_mapDefineds.end() )
		return false;

	o_int				= it->second;
	return true;
}
