#include "StdAfx.h"

#include "FLCSVParser.h"
//
//
//
//FLCSVParser::FLCSVParser( const TCHAR * szFileName ) : m_g( m_vecData ), m_nIndex( 0 ), m_pBuff( NULL ), m_nBuffSize( 0 ), m_nReadBuff( 0 )
//	CResFile file; 
//
//
//
//
////	std::vector< std::string > vec; 
////	using namespace boost;
////	typedef tokenizer< escaped_list_separator< char > > CSVToken;
////	CSVToken tk( m_pBuff, escaped_list_separator< char >( '\\', ',', '\"' ) ); 
//////	for( CSVToken::iterator i( tk.begin() ); i != tk.end(); ++i )  
//////	{    
//////		vec.push_back(*i); 
//////	} 
//
//
//
//FLCSVParser::FLCSVParser( const char * pMemory, const size_t nMemorySize ) : m_g( m_vecData ), m_nIndex( 0 ), m_pBuff( NULL ), m_nBuffSize( 0 ), m_nReadBuff( 0 )
//	//Load memory
//
//FLCSVParser::~FLCSVParser()
//
//const std::string & FLCSVParser::GetString() const
//
//void FLCSVParser::NextColumn() const
//
//BOOL FLCSVParser::GetLine()
//	//template <typename CharT, typename ParserT, typename SkipT>
//	//	parse_info<CharT const*>
//	//	parse(
//	//	CharT const*            str,
//	//	parser<ParserT> const&  p,
//	//	parser<SkipT> const&    skip);
//
//	//parse_info< char > pi = parse( m_pBuff + m_nReadBuff, m_g, space_p );		
//
//
//	//parse_info<> pi = parse( m_pBuff + m_nReadBuff, m_g, space_p );		
////#undef min
//
