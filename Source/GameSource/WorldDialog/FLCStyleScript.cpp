#include "stdafx.h"

#include "FLCStyleScript.h"

//#include "FLParser.h"

#include "FLDefinesToString.h"

#include "NpcScript.h"





VOID DebugOutput( TCHAR* strMsg, ... )
{
#if defined(DEBUG) | defined(_DEBUG)
	TCHAR strBuffer[2048];

	va_list args;
	va_start(args, strMsg);
	vsprintf_s( strBuffer, _countof( strBuffer ), strMsg, args );
	va_end(args);

	::strcat_s( strBuffer, _countof( strBuffer ), "\n" );

#else
	UNREFERENCED_PARAMETER(strMsg);
#endif
}


bool FLCStyleScript::CompileScript( FLCStyleReader & reader, map< string, FLExecuter_Sequence * > & o_map )
{
	vector< FLCStyleReader::FLToken > v;

	// read
	if( reader.Load( v ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T("[ ComplileScript Error : (%s) ]"), reader.GetPath() );
		RELEASE_BREAK;
		return false;
	}

	// complie
	vector< FLCStyleReader::FLToken >::const_iterator it = v.begin();
	vector< FLCStyleReader::FLToken >::const_iterator it_end = v.end();
	while( it != it_end )
	{
		// void function start	 
		const FLCStyleReader::FLToken ret = FLCStyleReader::PopToken( it, it_end );
		if( ret.e == FLCStyleReader::EOF_VALUE )
			break;

		RELEASE_ASSERT( ret.e == FLCStyleReader::NAME_VALUE && ::strcmp( ret.s.c_str(), "void" ) == 0 );

		// namespace
		const FLCStyleReader::FLToken nameSpace = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( nameSpace.e == FLCStyleReader::NAME_VALUE && ::strcmp( nameSpace.s.c_str(), "CNpcScript" ) == 0 );

		// ::
		const FLCStyleReader::FLToken n1 = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( n1.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( n1.s.c_str(), ":" ) == 0 );
		const FLCStyleReader::FLToken n2 = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( n2.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( n2.s.c_str(), ":" ) == 0 );


		// Function name
		const FLCStyleReader::FLToken func = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( func.e == FLCStyleReader::NAME_VALUE );

		// (
		const FLCStyleReader::FLToken o = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( o.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( o.s.c_str(), "(" ) == 0  );
		//	)
		const FLCStyleReader::FLToken c = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( c.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( c.s.c_str(), ")" ) == 0 );


		// {
		const FLCStyleReader::FLToken open = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( open.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( open.s.c_str(), "{" ) == 0 );

		// Function body
		FLExecuter_Sequence * p = compileProcess( it, it_end );
		RELEASE_ASSERT( p != NULL );

		// Function end		// }
		const FLCStyleReader::FLToken close = FLCStyleReader::PopToken( it, it_end );
		RELEASE_ASSERT( close.e == FLCStyleReader::SPECIAL_VALUE && ::strcmp( close.s.c_str(), "}" ) == 0 );

		// insert
		RELEASE_ASSERT( o_map.insert( make_pair( func.s, p ) ).second == TRUE );
	}
	return true;
}


FLExecuter_Sequence * FLCStyleScript::compileProcess( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	static size_t		depth = 0;

	++depth;


	FLExecuter_Sequence * pExec = new FLExecuter_Sequence( 0 );

	FLExecuter_If * pIf			= NULL;
	BOOL bIfPasing				= FALSE;

	for( ; it != it_end;  )
	{
		const FLCStyleReader::FLToken & r	= *it;
		switch( r.e )
		{
		case FLCStyleReader::NAME_VALUE:
			{
				if( ::strcmp( r.s.c_str(), "if" ) == 0 )
				{
					if( bIfPasing == TRUE )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : DUPLICATE IF ]" ), r.l, r.s.c_str() );	
						DEBUG_BREAK;
						return NULL;
					}

					// ()
					{
						bIfPasing	= TRUE;

						pIf			= new FLExecuter_If( r.l );
						pIf->AddCondition( * new_IfSentence( it, it_end ) );							//Add condition.
					}

					// {}
					{
						const FLCStyleReader::FLToken o = FLCStyleReader::PopToken( it, it_end );
						if( ::strcmp( o.s.c_str(), "{" ) != 0 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Missing brace '{' after IF statement. ]" ), o.l, o.s.c_str() );	
							DEBUG_BREAK;	
							return NULL;
						}

						FLExecuter_Sequence * pSeq =  compileProcess( it, it_end );

						pIf->AddSequence( * pSeq );
						const FLCStyleReader::FLToken c = FLCStyleReader::PopToken( it, it_end );
						if( ::strcmp( c.s.c_str(), "}" ) != 0 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Missing brace '}' after IF statement. ]" ), c.l, c.s.c_str() );
							DEBUG_BREAK;
							return NULL;
						}

						//Is it the end of the if?
						if( it == it_end || ::strcmp( (*it).s.c_str(), "else" ) != 0 && ::strcmp( (*it).s.c_str(), "it" ) != 0 )
						{
							pExec->AddExecuter( *pIf );
							pIf			= NULL;
							bIfPasing	= FALSE;
						}
					}
				}
				else if( ::strcmp( r.s.c_str(), "else" ) == 0 )
				{
					if( bIfPasing == FALSE )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s): else statement without if statement. ]" ), r.l, r.s.c_str() );	
						DEBUG_BREAK;
						return NULL;
					}

					++it;
					// ()
					if( ::strcmp( (*it).s.c_str(), "if" ) == 0 )
					{
						pIf->AddCondition( * new_IfSentence( it, it_end ) );							//Add condition.
					}

					// {}
					{
						const FLCStyleReader::FLToken o = FLCStyleReader::PopToken( it, it_end );
						if( ::strcmp( o.s.c_str(), "{" ) != 0 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Missing brace '{' after IF statement. ]" ), o.l, o.s.c_str() );	
							DEBUG_BREAK;
							return NULL;
						}

						FLExecuter_Sequence * pSeq =  compileProcess( it, it_end );

						pIf->AddSequence( * pSeq );
						const FLCStyleReader::FLToken c = FLCStyleReader::PopToken( it, it_end );
						if( ::strcmp( c.s.c_str(), "}" ) != 0 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Missing brace '}' after IF statement. ]" ), c.l, c.s.c_str() );	
							DEBUG_BREAK;
							return NULL;
						}

						//Is it the end of the if?
						if( it == it_end || ( ::strcmp( (*it).s.c_str(), "else" ) != 0 && ::strcmp( (*it).s.c_str(), "it" ) != 0 ) )
						{
							pExec->AddExecuter( *pIf );
							pIf			= NULL;
							bIfPasing	= FALSE;
						}
					}
				}
				else		//function
				{
					for( ; it != it_end; )
					{
						pExec->AddExecuter( * new_Arg( it, it_end ) );
						const FLCStyleReader::FLToken c = FLCStyleReader::PopToken( it, it_end );
						if( ::strcmp( c.s.c_str(), ";" ) != 0 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Missing ';' after statement. ]" ), c.l, c.s.c_str() );	
							DEBUG_BREAK;
							return NULL;
						}

						break;
					}
				}
			}
			break;
		case FLCStyleReader::EOF_VALUE:
			break;

		case FLCStyleReader::SPECIAL_VALUE:
			{
				//If the upper brace is encountered
				const FLCStyleReader::FLToken c = FLCStyleReader::GetToken( it, it_end );
				if( ::strcmp( c.s.c_str(), "}" ) != 0 )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) :Missing brace '}'. ]" ), c.l, c.s.c_str() );	
					DEBUG_BREAK;
					return NULL;
				}
				--depth;

				return pExec;					//One depth has ended.
			}
			break;
		case FLCStyleReader::NUMBERIC_VALUE:
		case FLCStyleReader::STRING_VALUE:
		default:
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ line(%u) s(%s) : Unsupported character. ]" ), r.l, r.s.c_str() );	
				DEBUG_BREAK;
				return NULL; 
			}
		}
	}

	--depth;
	return pExec;
}



//------------------------------------------------------------------------------------------------------//


E_OPERATION_TYPE 
FLCStyleScript::GetOperationType( const string & op )
{
	if( ::strcmp( op.c_str(), "+" ) == 0 
		|| ::strcmp( op.c_str(), "-" ) == 0 )
		return CALC_ADD_SUB_OPERATION;

	if( ::strcmp( op.c_str(), "/" ) == 0 
		|| ::strcmp( op.c_str(), "*" ) == 0 
		|| ::strcmp( op.c_str(), "%" ) == 0 )
		return CALC_MUL_DIV_OPERATION;

	if( ::strcmp( op.c_str(), "<=" ) == 0		//ARITHMETIC 
		|| ::strcmp( op.c_str(), ">=" ) == 0 
		|| ::strcmp( op.c_str(), "<" ) == 0 
		|| ::strcmp( op.c_str(), ">" ) == 0 
		|| ::strcmp( op.c_str(), "==" ) == 0 )
		return ARITHMETIC_COMPARE_OPERATION;

	if( ::strcmp( op.c_str(), "||" ) == 0 
		|| ::strcmp( op.c_str(), "&&" ) == 0 )		//LOGICAL
		return LOGIC_CALC_OPERATION;

	return NONE_OPERATION;
}

FLExecuter_Sentence * 
//IExecuter *
FLCStyleScript::new_IfSentence( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	const FLCStyleReader::FLToken op		= FLCStyleReader::PopToken( it, it_end );
	if( ::strcmp( op.s.c_str(), "if" ) != 0 )	//There is no if statement.
	{
		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) : No if statement.", op.l, op.s.c_str() );
		DEBUG_BREAK;
		return NULL;
	}

	const FLCStyleReader::FLToken start	= FLCStyleReader::PopToken( it, it_end );
	if( ::strcmp( start.s.c_str(), "(" ) != 0 )		//There is no (  after if. line
	{
		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) : Missing '(' in if statement.", start.l, start.s.c_str() );
		DEBUG_BREAK;
		return NULL;
	}

	FLExecuter_Sentence * pSentence = new_Sentence( it, it_end );
	//IExecuter * pSentence = new_Sentence( it, it_end );
	if( pSentence == NULL )							//There is no condition.
	{
		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) : If condition is missing or invalid.", op.l, op.s.c_str() );
		DEBUG_BREAK;
		return NULL;
	}

	const FLCStyleReader::FLToken end	= FLCStyleReader::PopToken( it, it_end );
	if( ::strcmp( end.s.c_str(), ")" ) != 0 )		//There is no (  after if. line
	{
		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) : Missing ')' in if statement.", end.l, end.s.c_str() );
		DEBUG_BREAK;
		return NULL;
	}

	return pSentence;
}

//FLExecuter_Sentence * 
//FLCStyleScript::new_Sentence( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
//{
//	FLExecuter_Sentence * pSentence	= new FLExecuter_Sentence( 0 );
//
//	//IExecuter *		pVec = NULL;
//	E_OPERATION_TYPE old			= NONE_OPERATION;
//	FLExecuter_CalcVec * pCalcVec	= NULL;
//
//	// When the argument is not an operation
//	IExecuter * pLeft				= new_Arg( it, it_end );
//	const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
//	if( ::strcmp( op.s.c_str(), ")" ) == 0 || ::strcmp( op.s.c_str(), ";" ) == 0 || ::strcmp( op.s.c_str(), "," ) == 0 )	// only a left argument here
//	{
//		pSentence->Add( *pLeft );
//		return pSentence;
//	}
//
//	//When the argument is an operation
//	for( ;; )
//	{
//		// If finished
//		const FLCStyleReader::FLToken op	= FLCStyleReader::GetToken( it, it_end );
//		if( ::strcmp( op.s.c_str(), ")" ) == 0 || ::strcmp( op.s.c_str(), ";" ) == 0 || ::strcmp( op.s.c_str(), "," ) == 0 )// only a left argument here
//		{
//			if( pCalcVec != NULL )
//				pSentence->Add( *pCalcVec );
//			break;
//		}
//
//		//skip op
//		++it;
//
//		// operation type check
//		const E_OPERATION_TYPE curr	= GetOperationType( op.s );
//		if( curr == NONE_OPERATION )
//		{
//			FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) is an invalid symbol.", op.l, op.s.c_str() );
//			DEBUG_BREAK;
//			return NULL;
//		}
//
//
//		// right
//		IExecuter * pRight	= new_Arg( it, it_end );
//
//
//		// If it is an arithmetic operation.
//		if( old != curr && curr == CALC_OPERATION )			//if first of operation		NEW VEC 
//		{
//			pCalcVec		= new FLExecuter_CalcVec( op.l );
//		}
//
//		if( curr == CALC_OPERATION )						//if operation				VEC->add
//		{
//			FLExecuter_Calc * pCalc = new FLExecuter_Calc( pLeft->GetLine(), *pLeft, op.s, *pRight );
//			pCalcVec->Add( *pCalc );
//
//			old				= curr;
//			pLeft			= pCalc;
//			continue;
//		}
//
//		if( old != curr && old == CALC_OPERATION )			//if last of operation		GROUP->add
//		{
//			pSentence->Add( *pCalcVec );
//
//			pCalcVec		= NULL;
//			old				= curr;
//
//			continue;
//		}
//
//		// For cases other than arithmetic operations 
//		pLeft					= new_Operation( pLeft->GetLine(), *pLeft, op.s, *pRight );
//
//		pSentence->Add( * pLeft );
//	}
//
//	return pSentence;
//}

//
//FLExecuter_Sentence * 
//FLCStyleScript::new_Sentence( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
//{
//	FLExecuter_Sentence * pSentence	= new FLExecuter_Sentence( 0 );
//
//
//	// When the argument is not an operation
//	IExecuter * pLeft				= new_Arg( it, it_end );
//	const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
//	if( ::strcmp( op.s.c_str(), ")" ) == 0 || ::strcmp( op.s.c_str(), ";" ) == 0 || ::strcmp( op.s.c_str(), "," ) == 0 )	// only a left argument here
//	{
//		pSentence->Add( *pLeft );
//		return pSentence;
//	}
//
//	//IExecuter *		pVec = NULL;
//	E_OPERATION_TYPE old			= NONE_OPERATION;
//	FLExecuter_CalcVec * pCalcVec	= NULL;
//
//	//When the argument is an operation
//	for( ;; )
//	{
//		// If finished
//		const FLCStyleReader::FLToken op	= FLCStyleReader::GetToken( it, it_end );
//		if( ::strcmp( op.s.c_str(), ")" ) == 0 || ::strcmp( op.s.c_str(), ";" ) == 0 || ::strcmp( op.s.c_str(), "," ) == 0 )// only a left argument here
//		{
//			if( pCalcVec != NULL )
//				pSentence->Add( *pCalcVec );
//			break;
//		}
//
//		//skip op
//		++it;
//
//		// operation type check
//		const E_OPERATION_TYPE curr	= GetOperationType( op.s );
//		if( curr == NONE_OPERATION )
//		{
//			FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) is an invalid symbol.", op.l, op.s.c_str() );
//			DEBUG_BREAK;
//			return NULL;
//		}
//
//
//		// right
//		IExecuter * pRight	= new_Arg( it, it_end );
//
//
//		// If it is an arithmetic operation.
//		if( old != curr && curr == CALC_OPERATION )			//if first of operation		NEW VEC 
//		{
//			pCalcVec		= new FLExecuter_CalcVec( op.l );
//		}
//
//		if( curr == CALC_OPERATION )						//if operation				VEC->add
//		{
//			FLExecuter_Calc * pCalc = new FLExecuter_Calc( pLeft->GetLine(), *pLeft, op.s, *pRight );
//			pCalcVec->Add( *pCalc );
//
//			old				= curr;
//			pLeft			= pCalc;
//			continue;
//		}
//
//		if( old != curr && old == CALC_OPERATION )			//if last of operation		GROUP->add
//		{
//			pSentence->Add( *pCalcVec );
//
//			pCalcVec		= NULL;
//			old				= curr;
//
//			continue;
//		}
//
//		// For cases other than arithmetic operations 
//		pLeft					= new_Operation( pLeft->GetLine(), *pLeft, op.s, *pRight );
//
//		pSentence->Add( * pLeft );
//	}
//
//	return pSentence;
//}


IExecuter * 
FLCStyleScript::new_Arg( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	const FLCStyleReader::FLToken arg	= FLCStyleReader::PopToken( it, it_end );	
	switch( arg.e )
	{
	case FLCStyleReader::NAME_VALUE:		
		{
			int num = 0;
			if( FLDefinedsToString::GetInstance().GetInt( num, arg.s.c_str() ) == true )		//number
			{
				return new FLExecuter_Number( arg.l, num );
			}

			return new_Funtion( arg.s, it, it_end );		//funtion
		}
		break;
	case FLCStyleReader::NUMBERIC_VALUE:	//Number
		return new FLExecuter_Number( arg.l, ::atoi( arg.s.c_str() ) );
		break;
	case FLCStyleReader::SPECIAL_VALUE:
		{
			//Number
			if( ::strcmp( arg.s.c_str(), "+" ) == 0 || ::strcmp( arg.s.c_str(), "-" ) == 0 )
			{
				const FLCStyleReader::FLToken num = FLCStyleReader::PopToken( it, it_end );
				if( num.e != FLCStyleReader::NUMBERIC_VALUE )
				{
					FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) Sign attached to a non-number.", num.l, num.s.c_str() );
					DEBUG_BREAK;
					return NULL;
				}
				if( ::strcmp( arg.s.c_str(), "+" ) == 0 )
					return new FLExecuter_Number( num.l, ::atoi( num.s.c_str() ) );
				else //if( ::strcmp( arg.s.c_str(), "-" ) == 0 )
					return new FLExecuter_Number( num.l, ::atoi( num.s.c_str() ) * -1 );
			}

			// Parenthesis start
			if( ::strcmp( arg.s.c_str(), "(" ) != 0 )
			{
				FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) Missing opening parenthesis '('.", arg.l, arg.s.c_str() );
				DEBUG_BREAK;
				return NULL;
			}

			IExecuter * pNew	= new_Sentence( it, it_end );
			const FLCStyleReader::FLToken close = FLCStyleReader::PopToken( it, it_end );
			if( ::strcmp( close.s.c_str(), ")" ) != 0 )					//There is no closing part.
			{
				FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) Missing closing parenthesis ')'.", close.l, close.s.c_str() );
				DEBUG_BREAK;
				return NULL;
			}
			return pNew;
		}
		break;

	default:
		{
			FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) Not a valid character ]", arg.l, arg.s.c_str() );
			DEBUG_BREAK;
			return NULL;
		}
		break;
	}

//	return NULL;
}

//IExecuter_BinaryOperation * 
//FLCStyleScript::new_Operation( const size_t line, IExecuter & l, const string & op, IExecuter & r )
//{
//	const E_OPERATION_TYPE e = GetOperationType( op );
//
//	if( e == LOGIC_CALC_OPERATION )
//		return new FLExecuter_LogicCmp( line, l, op, r );
//	else if( e == ARITHMETIC_COMPARE_OPERATION )
//		return new FLExecuter_ArithmeticCmp( line, l, op, r );
//	else if( e == CALC_OPERATION )
//		return new FLExecuter_Calc( line, l, op, r );
//	
//
//	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) value(%s) is neither an arithmetic nor a comparison operation. ]", line, op.c_str() );
//	DEBUG_BREAK;
//	return NULL;
//}

FLExecuter_Function * 
FLCStyleScript::new_Funtion( const string & name, vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	const FLCStyleReader::FLToken s		= FLCStyleReader::PopToken( it, it_end );	
	if( ::strcmp( s.s.c_str(), "(" ) != 0 )		// There is no function start.
	{
		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) function(%s) Missing function start '('.", s.l, name.c_str() );
		DEBUG_BREAK;
		return NULL;
	}

	FLExecuter_Function * func	= new FLExecuter_Function( s.l, name );
	for( ;; )
	{
		//Function end
		if( ::strcmp( (*it).s.c_str(), ")" ) == 0 )
		{
			++it;
			break;
		}

		// arg start
		IExecuter * arg			= new_Sentence( it, it_end );
		if( arg == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, "[ line(%u) function(%s) Invalid argument.", s.l, name.c_str() );
			DEBUG_BREAK;
			return NULL;
		}

		func->AddArgs( *arg );

		// If there are more arguments
		if( ::strcmp( (*it).s.c_str(), "," ) == 0 )
		{
			++it;
			continue;
		}

		if( ::strcmp( (*it).s.c_str(), ")" ) != 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, "[ line(%u) function(%s) Missing function end ')'.", s.l, name.c_str() );
			DEBUG_BREAK;
			return NULL;
		}
	}

	return func;
}


bool FLCStyleScript::FindFunction( const string & func )
{
	return FindNPCFunction( func );
}

bool FLCStyleScript::CallFunction( const string & func )
{
	return CallNPCFunction( func );
}



//------------------------------------------------------------------------------------------------//

//int FLExecuter_Noop::Execute()
//{
//	DebugOutput( "[%06d] _noop : 0 ", GetLine() );
//	return 0;
//}

//------------------------------------------------------------------------------------------------//

FLExecuter_Number::FLExecuter_Number( const size_t line, const int num ) 
: m_line( line ), m_num( num )
{

}

int FLExecuter_Number::Execute()
{
	DebugOutput( "[%06d] num : %d ", m_line, m_num );
	return m_num;
}

//------------------------------------------------------------------------------------------------//

FLExecuter_Function::FLExecuter_Function( const size_t line, const string & str ) 
: m_line( line ), m_strFuntion( str )
{

}

FLExecuter_Function::~FLExecuter_Function()
{
	for( vector< IExecuter * >::iterator it = m_args.begin(); it != m_args.end(); ++it )
		delete *it;
}

void FLExecuter_Function::AddArgs( IExecuter & op )
{
	m_args.push_back( &op );
}

int FLExecuter_Function::Execute()
{
	DebugOutput( "[%06d] f%s : %d ", m_line, m_strFuntion.c_str(), 0 );

	// args
	vector< int > args;
	for( vector< IExecuter * >::iterator it = m_args.begin(); it != m_args.end(); ++it )
	{
		IExecuter * p		= *it;
		const int n			= p->Execute();
		args.push_back( n );
	}

	// execute
	if( GetNPCScriptInstance().m_pInfo == NULL )			
	{
		//FLERROR_LOG( PROGRAM_NAME, _T("[ line(%u) func(%s) : ]"), m_line, m_strFuntion.c_str() );	//  May be NULL due to the recursive call of CWorldDialog::Run.
		//DEBUG_BREAK;
		return 0;
	}
	
	return GetNPCScriptInstance().CallIncomeFunc( m_strFuntion.c_str(), args );
}

//------------------------------------------------------------------------------------------------//

//FLExecuter_Calc::FLExecuter_Calc( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
//: IExecuter_BinaryOperation( line, l, op, r )
//{
//	if( FLCStyleScript::GetOperationType( op ) != CALC_OPERATION )
//	{
//		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) is an invalid operation argument.]", l.GetLine(), op.c_str() );
//		DEBUG_BREAK;
//	}
//}
//
//FLExecuter_Calc::~FLExecuter_Calc()
//{
//	delete m_l;
//	delete m_r;
//}
//
//int FLExecuter_Calc::Execute()
//{
//	return execute( *m_l, m_op, *m_r );
//}
//
//int FLExecuter_Calc::Execute_ModifyLeftValue( const int l )
//{
//	FLExecuter_Number tmp( 0, l );
//	return execute( tmp, m_op, *m_r );
//}
//
//int FLExecuter_Calc::Execute_ModifyRightValue( const int r )
//{
//	FLExecuter_Number tmp( 0, r );
//	return execute( *m_l, m_op, tmp );
//}
//
//int FLExecuter_Calc::Execute_ModifyValue( const int l, const int r )
//{
//	FLExecuter_Number tmpL( 0, l );
//	FLExecuter_Number tmpR( 0, r );
//	return execute( tmpL, m_op, tmpR );
//}
//
//int FLExecuter_Calc::execute( IExecuter & l, const std::string & op, IExecuter & r )
//{
//	const int nl			= l.Execute();
//	const int nr			= r.Execute();
//
//	DebugOutput( "[%06d] %d (%s) %d ", m_line, nl, op.c_str(), nr );
//
//	// Arithmetic operation
//	if( ::strcmp( op.c_str(), "+" ) == 0 )
//	{
//		return nl + nr;
//	}
//	else if( ::strcmp( op.c_str(), "-" ) == 0 )
//	{
//		return nl - nr;
//	}
//	else if( ::strcmp( op.c_str(), "/" ) == 0 )
//	{
//		return nl / nr;
//	}
//	else if( ::strcmp( op.c_str(), "*" ) == 0 )
//	{
//		return nl * nr;
//	}
//
//	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) is an invalid operation argument.]", l.GetLine(), op.c_str() );
//	DEBUG_BREAK;
//	return 0;
//}
//------------------------------------------------------------------------------------------------//

//FLExecuter_Cmp::FLExecuter_Cmp( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
//: IExecuter_BinaryOperation( line, l, op, r )
//{
//	DEBUG_ASSERT( FLCStyleScript::GetOperationType( op ) == COMPARE_OPERATION );
//}
//
//FLExecuter_Cmp::~FLExecuter_Cmp()
//{
//	delete m_l;
//	delete m_r;
//}
//
//int FLExecuter_Cmp::Execute()
//{
//	return execute( *m_l, m_op, *m_r );
//}
//
//int FLExecuter_Cmp::Execute_ModifyLeftValue( const int l )
//{
//	FLExecuter_Number ll( 0, l );
//	return execute( ll, m_op, *m_r );
//}
//
//int FLExecuter_Cmp::Execute_ModifyRightValue( const int r )
//{
//	FLExecuter_Number rr( 0, r );
//	return execute( *m_l, m_op, rr );
//}
//
//int FLExecuter_Cmp::Execute_ModifyValue( const int l, const int r )
//{
//	FLExecuter_Number ll( 0, l );
//	FLExecuter_Number rr( 0, r );
//	return execute( ll, m_op, rr );
//}
//
//int FLExecuter_Cmp::execute( IExecuter & l, const std::string & op, IExecuter & r )
//{
//	DebugOutput( "[%06d] ? (%s) ? ", m_line, op.c_str() );
//
//	//// Comparison operation
//	if( ::strcmp( op.c_str(), "==" ) == 0 )
//	{
//		return l.Execute() == r.Execute();
//	}
//	else if( ::strcmp( op.c_str(), "||" ) == 0 )
//	{
//		return l.Execute() || r.Execute();	
//	}
//	else if( ::strcmp( op.c_str(), "&&" ) == 0 )
//	{
//		return l.Execute() && r.Execute();
//	}
//	else if( ::strcmp( op.c_str(), "<=" ) == 0 )
//	{
//		return l.Execute() <= r.Execute();
//	}
//	else if( ::strcmp( op.c_str(), ">=" ) == 0 )
//	{
//		return l.Execute() >= r.Execute();
//	}
//	else if( ::strcmp( op.c_str(), "<" ) == 0 )
//	{
//		return l.Execute() < r.Execute();
//	}
//	else if( ::strcmp( op.c_str(), ">" ) == 0 )
//	{
//		return l.Execute() > r.Execute();
//	}
//
//	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) is an invalid comparison argument.]", l.GetLine(), op.c_str() );
//	DEBUG_BREAK;
//	return 0;
//}


//------------------------------------------------------------------------------------------------//

FLExecuter_Sequence::~FLExecuter_Sequence()
{
	for( vector< IExecuter * >::iterator it = m_vecOp.begin(); it != m_vecOp.end(); ++it )
	{
		IExecuter * p	= *it;
		delete p;
	}
}

void FLExecuter_Sequence::AddExecuter( IExecuter & p )
{
	m_vecOp.push_back( &p );
}

int FLExecuter_Sequence::Execute()
{
	for( vector< IExecuter * >::iterator it = m_vecOp.begin(); it != m_vecOp.end(); ++it )
	{
		IExecuter * p	= *it;
		p->Execute();
	}

	return 0;
}


//----------------------------------------------------------------------------------------------------//
FLExecuter_If::~FLExecuter_If()
{
	for( vector< FLExecuter_Sentence * >::iterator it = m_vecConditions.begin(); it != m_vecConditions.end(); ++it )		
	{
		IExecuter * p		= *it;
		delete p;
	}

	for( vector< FLExecuter_Sequence * >::iterator it = m_vecProcess.begin(); it != m_vecProcess.end(); ++it )		
	{
		IExecuter * p		= *it;
		delete p;
	}

	if( m_pLastElseProcess != NULL )
		delete m_pLastElseProcess;
}

void FLExecuter_If::AddCondition( FLExecuter_Sentence & p )
{
	m_vecConditions.push_back( &p );
}

void FLExecuter_If::AddSequence( FLExecuter_Sequence & p )
{
	if( m_vecConditions.size() == m_vecProcess.size() )
	{
		m_pLastElseProcess		= &p;
		return;
	}

	m_vecProcess.push_back( &p );
}

int FLExecuter_If::Get_GotoIndex()
{
	int i = 0;
	for( vector< FLExecuter_Sentence * >::iterator it = m_vecConditions.begin(); it != m_vecConditions.end(); ++it, ++i )		
	{
		IExecuter * p		= *it;
		if( p->Execute() != 0 )
			return i;
	}
	return -1;			//If there is no condition, it is the last else condition
}

int FLExecuter_If::Execute()
{
	const int i			= Get_GotoIndex();
	if( i == -1 )
	{
		if( m_pLastElseProcess != NULL )			//If there is a last ELSE
			return m_pLastElseProcess->Execute();

		return 0;
	}

	return m_vecProcess.at( i )->Execute();
}



//--------------------------------------------------------------------------------------------------------//

//
//FLExecuter_CalcVec::~FLExecuter_CalcVec()
//{
//	for( vector< FLExecuter_Calc * >::iterator it = m_vecMulDiv.begin(); it != m_vecMulDiv.end(); ++it )
//	{
//		IExecuter_BinaryOperation * p	= *it;
//		delete p;
//	}
//
//	for( vector< FLExecuter_Calc * >::iterator it = m_vecSumSub.begin(); it != m_vecSumSub.end(); ++it )
//	{
//		IExecuter_BinaryOperation * p	= *it;
//		delete p;
//	}
//
//
//}
//
//void FLExecuter_CalcVec::Add( FLExecuter_Calc & p )
//{
//	if( ::strcmp( p.m_op.c_str(), "/" ) == 0 || ::strcmp( p.m_op.c_str(), "*" ) == 0 )
//	{
//		m_vecMulDiv.push_back( &p );
//		return;
//	}
//
//	if( ::strcmp( p.m_op.c_str(), "+" ) == 0 || ::strcmp( p.m_op.c_str(), "-" ) == 0 )
//	{
//		m_vecSumSub.push_back( &p );
//		return;
//	}
//
//	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) is an invalid operation object.]", p.GetLine(), p.m_op.c_str() );
//	DEBUG_BREAK;
//}
//
//int FLExecuter_CalcVec::Execute()
//{
//	if( m_vecMulDiv.empty() == true && m_vecSumSub.empty() == true )
//	{
//		FLERROR_LOG( PROGRAM_NAME, "[ line(%u) nothing to compute ]", GetLine() );
//		DEBUG_BREAK;
//		return 0;
//	}
//
//
//	int left			= 0;
//
//	if( m_vecMulDiv.empty() == false )
//	{
//		vector< FLExecuter_Calc * >::iterator it = m_vecMulDiv.begin();
//		IExecuter * p	= *it;
//		left			= p->Execute();
//		++it;
//		for( ; it != m_vecMulDiv.end(); ++it )
//		{
//			IExecuter_BinaryOperation * p	= *it;
//			left			= p->Execute_ModifyLeftValue( left );
//		}
//
//		for( vector< FLExecuter_Calc * >::iterator it = m_vecSumSub.begin(); it != m_vecSumSub.end(); ++it )
//		{
//			IExecuter_BinaryOperation * p	= *it;
//			left			= p->Execute_ModifyLeftValue( left );
//		}
//		return left;
//	}
//	else if( m_vecSumSub.empty() == false )
//	{
//		vector< FLExecuter_Calc * >::iterator it = m_vecSumSub.begin();
//		IExecuter * p	= *it;
//		left			= p->Execute();
//		++it;
//
//		for( ; it != m_vecSumSub.end(); ++it )
//		{
//			IExecuter_BinaryOperation * p	= *it;
//			left			= p->Execute_ModifyLeftValue( left );
//		}
//		return left;
//	}
//
//	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) nothing to compute ]", GetLine() );
//	DEBUG_BREAK;
//	return 0;
//}


//--------------------------------------------------------------------------------------------------------//

FLExecuter_Sentence::~FLExecuter_Sentence()
{
	for( vector< IExecuter * >::iterator it = m_vec.begin(); it != m_vec.end(); ++it )
		delete *it;

}

int FLExecuter_Sentence::Execute()
{
	map< DWORD /* IExecuter* key */, int >		mapResult;

	int ret				= 0;

	for( vector< IExecuter * >::iterator it = m_vec.begin(); it != m_vec.end(); ++it )
	{
		IExecuter_BinaryOperation * p		= dynamic_cast< IExecuter_BinaryOperation *>( *it );
		if( p == NULL )
		{
			IExecuter * op	= *it;
			ret				= op->Execute();
			mapResult.insert( make_pair( reinterpret_cast< DWORD >( p ), ret ) );
			continue;
		}

		map< DWORD, int >::const_iterator it_l		= mapResult.find( reinterpret_cast< DWORD >( p->m_l ) );
		map< DWORD, int >::const_iterator it_r		= mapResult.find( reinterpret_cast< DWORD >( p->m_r ) );
		if( it_l != mapResult.end() && it_r != mapResult.end() )
			ret			= p->Execute_ModifyValue( it_l->second, it_r->second );
		else if( it_l != mapResult.end() )
			ret			= p->Execute_ModifyLeftValue( it_l->second );
		else if( it_r != mapResult.end() )
			ret			= p->Execute_ModifyLeftValue( it_r->second );
		else
			ret			= p->Execute();	

		mapResult.insert( make_pair( reinterpret_cast< DWORD >( p ), ret ) );
	}
	return ret;
}

void FLExecuter_Sentence::Add( IExecuter & p ) 
{
	m_vec.push_back( &p );
}





//---------------------------------------------------------------------------------------------------------------------------------//





FLExecuter_LogicCmp::FLExecuter_LogicCmp( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
: IExecuter_BinaryOperation( line, l, op, r )
{
	RELEASE_ASSERT( FLCStyleScript::GetOperationType( op ) == LOGIC_CALC_OPERATION );
}

FLExecuter_LogicCmp::~FLExecuter_LogicCmp()
{
	delete m_l;
	delete m_r;
}

int FLExecuter_LogicCmp::Execute()
{
	return execute( *m_l, m_op, *m_r );
}

int FLExecuter_LogicCmp::Execute_ModifyLeftValue( const int l )
{
	FLExecuter_Number ll( 0, l );
	return execute( ll, m_op, *m_r );
}

int FLExecuter_LogicCmp::Execute_ModifyRightValue( const int r )
{
	FLExecuter_Number rr( 0, r );
	return execute( *m_l, m_op, rr );
}

int FLExecuter_LogicCmp::Execute_ModifyValue( const int l, const int r )
{
	FLExecuter_Number ll( 0, l );
	FLExecuter_Number rr( 0, r );
	return execute( ll, m_op, rr );
}

int FLExecuter_LogicCmp::execute( IExecuter & l, const std::string & op, IExecuter & r )
{
	DebugOutput( "[%06d] ? (%s) ? ", m_line, op.c_str() );

	//// Comparison operation
	if( ::strcmp( op.c_str(), "==" ) == 0 )
	{
		return l.Execute() == r.Execute();
	}
	else if( ::strcmp( op.c_str(), "||" ) == 0 )
	{
		return l.Execute() || r.Execute();	
	}
	else if( ::strcmp( op.c_str(), "&&" ) == 0 )
	{
		return l.Execute() && r.Execute();
	}

	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) Invalid comparison argument.]", l.GetLine(), op.c_str() );
	DEBUG_BREAK;
	return 0;
}

//--

FLExecuter_ArithmeticCmp::FLExecuter_ArithmeticCmp( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
: IExecuter_BinaryOperation( line, l, op, r )
{
	RELEASE_ASSERT( FLCStyleScript::GetOperationType( op ) == ARITHMETIC_COMPARE_OPERATION );
}

FLExecuter_ArithmeticCmp::~FLExecuter_ArithmeticCmp()
{
	delete m_l;
	delete m_r;
}

int FLExecuter_ArithmeticCmp::Execute()
{
	return execute( *m_l, m_op, *m_r );
}

int FLExecuter_ArithmeticCmp::Execute_ModifyLeftValue( const int l )
{
	FLExecuter_Number ll( 0, l );
	return execute( ll, m_op, *m_r );
}

int FLExecuter_ArithmeticCmp::Execute_ModifyRightValue( const int r )
{
	FLExecuter_Number rr( 0, r );
	return execute( *m_l, m_op, rr );
}

int FLExecuter_ArithmeticCmp::Execute_ModifyValue( const int l, const int r )
{
	FLExecuter_Number ll( 0, l );
	FLExecuter_Number rr( 0, r );
	return execute( ll, m_op, rr );
}

int FLExecuter_ArithmeticCmp::execute( IExecuter & l, const std::string & op, IExecuter & r )
{
	DebugOutput( "[%06d] ? (%s) ? ", m_line, op.c_str() );

	//// Comparison operation
	if( ::strcmp( op.c_str(), "<=" ) == 0 )
	{
		return l.Execute() <= r.Execute();
	}
	else if( ::strcmp( op.c_str(), ">=" ) == 0 )
	{
		return l.Execute() >= r.Execute();
	}
	else if( ::strcmp( op.c_str(), "<" ) == 0 )
	{
		return l.Execute() < r.Execute();
	}
	else if( ::strcmp( op.c_str(), ">" ) == 0 )
	{
		return l.Execute() > r.Execute();
	}
	else if( ::strcmp( op.c_str(), "==" ) == 0 )
	{
		return l.Execute() == r.Execute();
	}

	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) Invalid comparison argument.]", l.GetLine(), op.c_str() );
	DEBUG_BREAK;
	return 0;
}

//--

FLExecuter_CalcAddSub::FLExecuter_CalcAddSub( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
: IExecuter_BinaryOperation( line, l, op, r )
{
	RELEASE_ASSERT( FLCStyleScript::GetOperationType( op ) == CALC_ADD_SUB_OPERATION );
}

FLExecuter_CalcAddSub::~FLExecuter_CalcAddSub()
{
	delete m_l;
	delete m_r;
}

int FLExecuter_CalcAddSub::Execute()
{
	return execute( *m_l, m_op, *m_r );
}

int FLExecuter_CalcAddSub::Execute_ModifyLeftValue( const int l )
{
	FLExecuter_Number ll( 0, l );
	return execute( ll, m_op, *m_r );
}

int FLExecuter_CalcAddSub::Execute_ModifyRightValue( const int r )
{
	FLExecuter_Number rr( 0, r );
	return execute( *m_l, m_op, rr );
}

int FLExecuter_CalcAddSub::Execute_ModifyValue( const int l, const int r )
{
	FLExecuter_Number ll( 0, l );
	FLExecuter_Number rr( 0, r );
	return execute( ll, m_op, rr );
}

int FLExecuter_CalcAddSub::execute( IExecuter & l, const std::string & op, IExecuter & r )
{
	DebugOutput( "[%06d] ? (%s) ? ", m_line, op.c_str() );

	//// Comparison operation
	if( ::strcmp( op.c_str(), "+" ) == 0 )
	{
		return l.Execute() + r.Execute();
	}
	else if( ::strcmp( op.c_str(), "-" ) == 0 )
	{
		return l.Execute() >= r.Execute();
	}

	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) Invalid comparison argument.]", l.GetLine(), op.c_str() );
	DEBUG_BREAK;
	return 0;
}


//--

FLExecuter_CalcMulDiv::FLExecuter_CalcMulDiv( const size_t line, IExecuter & l, const std::string & op, IExecuter & r )
: IExecuter_BinaryOperation( line, l, op, r )
{
	RELEASE_ASSERT( FLCStyleScript::GetOperationType( op ) == CALC_MUL_DIV_OPERATION );
}

FLExecuter_CalcMulDiv::~FLExecuter_CalcMulDiv()
{
	delete m_l;
	delete m_r;
}

int FLExecuter_CalcMulDiv::Execute()
{
	return execute( *m_l, m_op, *m_r );
}

int FLExecuter_CalcMulDiv::Execute_ModifyLeftValue( const int l )
{
	FLExecuter_Number ll( 0, l );
	return execute( ll, m_op, *m_r );
}

int FLExecuter_CalcMulDiv::Execute_ModifyRightValue( const int r )
{
	FLExecuter_Number rr( 0, r );
	return execute( *m_l, m_op, rr );
}

int FLExecuter_CalcMulDiv::Execute_ModifyValue( const int l, const int r )
{
	FLExecuter_Number ll( 0, l );
	FLExecuter_Number rr( 0, r );
	return execute( ll, m_op, rr );
}

int FLExecuter_CalcMulDiv::execute( IExecuter & l, const std::string & op, IExecuter & r )
{
	DebugOutput( "[%06d] ? (%s) ? ", m_line, op.c_str() );

	//// Comparison operation
	if( ::strcmp( op.c_str(), "*" ) == 0 )
	{
		return l.Execute() <= r.Execute();
	}
	else if( ::strcmp( op.c_str(), "/" ) == 0 )
	{
		return l.Execute() >= r.Execute();
	}
	else if( ::strcmp( op.c_str(), "%" ) == 0 )
	{
		return l.Execute() < r.Execute();
	}

	FLERROR_LOG( PROGRAM_NAME, "[ line(%u) (%s) Invalid comparison argument.]", l.GetLine(), op.c_str() );
	DEBUG_BREAK;
	return 0;
}


//---------------------------------------------------------------------------------------------------------------------


FLExecuter_Sentence * 
FLCStyleScript::new_Sentence( vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	FLExecuter_Sentence * pSentence	= new FLExecuter_Sentence( 0 );

	// When the argument is not an operation
	IExecuter * pLeft				= new_Arg( it, it_end );
	const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
	if( ::strcmp( op.s.c_str(), ")" ) == 0 || ::strcmp( op.s.c_str(), ";" ) == 0 || ::strcmp( op.s.c_str(), "," ) == 0 )	// only a left argument here
	{
		pSentence->Add( *pLeft );
		return pSentence;
	}

	FLExecuter_CalcSequence * pOneSentence	= new_TryLogicCmpSentence( pLeft, it, it_end );		//Attempt highest-priority operation.
	if( pOneSentence == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T("[ ComplieScript line(%d) : (%s) ]"), pLeft->GetLine(), (*it).s.c_str() );
		RELEASE_BREAK;
		return NULL;
	}
	
	pSentence->Add( *pOneSentence );
	
	return pSentence;
}

FLExecuter_CalcSequence * FLCStyleScript::new_TryLogicCmpSentence( IExecuter * pLeft, vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	RELEASE_ASSERT( pLeft != NULL );

	const FLCStyleReader::FLToken token = FLCStyleReader::GetToken( it, it_end );
	if( FLCStyleScript::IsSentenceEnd( token.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
		return NULL;

	FLExecuter_CalcSequence * pSequence	= NULL;
	IExecuter * left					= pLeft;
	for( ;; )
	{
		const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
		if( FLCStyleScript::GetOperationType( op.s ) != LOGIC_CALC_OPERATION )		//1. Search for lower-priority operations
		{
			//Find the lower tree.
			left						= new_TryArithmeticCmpSentence( left, it, it_end );	
			if( left == NULL )					//2. End?
				return pSequence;

			const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
			if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			{
				if( pSequence == NULL)
					pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
				pSequence->PushBack( left );
				return pSequence;
			}

			continue;
		}

		FLCStyleReader::PopToken( it, it_end );

		// Check whether there is a next priority.
		IExecuter * nextLeft			= new_Arg( it, it_end );
		RELEASE_ASSERT( nextLeft != NULL );

		IExecuter * right				= new_TryArithmeticCmpSentence( nextLeft, it, it_end );	//@@@@@@@@@Recursive call???????
		if( right == NULL )		
			right						= nextLeft;

		RELEASE_ASSERT( right != NULL );

		// One binary operation is complete.
		IExecuter_BinaryOperation * pCalc		= new FLExecuter_LogicCmp( left->GetLine(), *left, op.s, *right );
		RELEASE_ASSERT( pCalc != NULL );
		if( pSequence == NULL)
			pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
		pSequence->PushBack( pCalc );

		left							= pCalc;

		if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			return pSequence;
	}
}

FLExecuter_CalcSequence * FLCStyleScript::new_TryArithmeticCmpSentence( IExecuter * pLeft, vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	RELEASE_ASSERT( pLeft != NULL );

	const FLCStyleReader::FLToken token= FLCStyleReader::GetToken( it, it_end );
	if( FLCStyleScript::IsSentenceEnd( token.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
	{
		return NULL;
	}

	FLExecuter_CalcSequence * pSequence	= NULL;
	IExecuter * left					= pLeft;
	for( ;; )
	{
		const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
		if( FLCStyleScript::GetOperationType( op.s ) != ARITHMETIC_COMPARE_OPERATION )		//1. Search for lower-priority operations
		{
			//Find the lower tree.
			left						= new_TryCalcAddSub( left, it, it_end );	
			if( left == NULL )					//2. End?
				return pSequence;

			const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
			if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			{
				if( pSequence == NULL)
					pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
				pSequence->PushBack( left );
				return pSequence;
			}

			continue;
		}

		FLCStyleReader::PopToken( it, it_end );

		// Check whether there is a next priority.
		IExecuter * nextLeft			= new_Arg( it, it_end );
		RELEASE_ASSERT( nextLeft != NULL );
				
		IExecuter * right				= new_TryCalcAddSub( nextLeft, it, it_end );	//@@@@@@@@@Recursive call???????
		if( right == NULL )		
			right						= nextLeft;

		RELEASE_ASSERT( right != NULL );
		

		// One binary operation is complete.
		IExecuter_BinaryOperation * pCalc		= new FLExecuter_ArithmeticCmp( left->GetLine(), *left, op.s, *right );
		RELEASE_ASSERT( pCalc != NULL );
		if( pSequence == NULL)
			pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
		pSequence->PushBack( pCalc );

		left							= pCalc;

		if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			return pSequence;
	}
}


FLExecuter_CalcSequence * FLCStyleScript::new_TryCalcAddSub( IExecuter * pLeft, vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	RELEASE_ASSERT( pLeft != NULL );

	const FLCStyleReader::FLToken token= FLCStyleReader::GetToken( it, it_end );
	if( FLCStyleScript::IsSentenceEnd( token.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
	{
		return NULL;
	}

	FLExecuter_CalcSequence * pSequence	= NULL;
	IExecuter * left					= pLeft;
	for( ;; )
	{
		const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
		if( FLCStyleScript::GetOperationType( op.s ) != CALC_ADD_SUB_OPERATION )		//1. Search for lower-priority operations
		{
			//Find the lower tree.
			left						= new_TryCalcMulDiv( left, it, it_end );	
			if( left == NULL )					//2. End?
				return pSequence;

			const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
			if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			{
				if( pSequence == NULL)
					pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
				pSequence->PushBack( left );
				return pSequence;
			}

			continue;
		}

		FLCStyleReader::PopToken( it, it_end );

		// Check whether there is a next priority.
		IExecuter * nextLeft			= new_Arg( it, it_end );
		RELEASE_ASSERT( nextLeft != NULL );

		IExecuter * right				= new_TryCalcMulDiv( nextLeft, it, it_end );	//@@@@@@@@@Recursive call???????
		if( right == NULL )		
			right						= nextLeft;

		// One binary operation is complete.
		IExecuter_BinaryOperation * pCalc		= new FLExecuter_CalcAddSub( left->GetLine(), *left, op.s, *right );
		RELEASE_ASSERT( pCalc != NULL );
		if( pSequence == NULL )
			pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
		pSequence->PushBack( pCalc );

		left							= pCalc;

		if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			return pSequence;
	}
}

FLExecuter_CalcSequence * FLCStyleScript::new_TryCalcMulDiv( IExecuter * pLeft, vector< FLCStyleReader::FLToken >::const_iterator & it, vector< FLCStyleReader::FLToken >::const_iterator & it_end )
{
	RELEASE_ASSERT( pLeft != NULL );

	const FLCStyleReader::FLToken token= FLCStyleReader::GetToken( it, it_end );
	if( FLCStyleScript::IsSentenceEnd( token.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
	{
		return NULL;
	}

	FLExecuter_CalcSequence * pSequence	= NULL;
	IExecuter * left					= pLeft;
	for( ;; )
	{
		const FLCStyleReader::FLToken op= FLCStyleReader::GetToken( it, it_end );
		if( FLCStyleScript::GetOperationType( op.s ) != CALC_MUL_DIV_OPERATION )		//1. Search for lower-priority operations
		{
			return pSequence;
		}

		FLCStyleReader::PopToken( it, it_end );

		IExecuter * right				= new_Arg( it, it_end );
		RELEASE_ASSERT( right != NULL );

		// One binary operation is complete.
		IExecuter_BinaryOperation * pCalc		= new FLExecuter_CalcMulDiv( left->GetLine(), *left, op.s, *right );
		RELEASE_ASSERT( pCalc != NULL );
		if( pSequence == NULL )
			pSequence					= new FLExecuter_CalcSequence( left->GetLine() );
		pSequence->PushBack( pCalc );

		left							= pCalc;

		if( FLCStyleScript::IsSentenceEnd( op.s ) == true )				//A unary comes in.  // If removed, NULL goes out.
			return pSequence;
	}
}

//----------------------------------------------------------------------------------------------//

FLExecuter_CalcSequence::FLExecuter_CalcSequence( const size_t line ) : m_line( line )
{

}

FLExecuter_CalcSequence::~FLExecuter_CalcSequence()
{
	for( vector< IExecuter * >::iterator it = m_vecSequence.begin(); it != m_vecSequence.end(); ++it )
	{
		delete *it;
	}
}

int FLExecuter_CalcSequence::Execute()
{
	vector< IExecuter * >::iterator it = m_vecSequence.begin();
	IExecuter * p		= *it;
	int left			= p->Execute();
	++it;
	for( ; it != m_vecSequence.end(); ++it )
	{
		IExecuter_BinaryOperation * p	= dynamic_cast< IExecuter_BinaryOperation * >( *it );
		DEBUG_ASSERT( p != NULL );

		if( p != NULL )
			left						= p->Execute_ModifyLeftValue( left );
	}

	return left;
}

size_t FLExecuter_CalcSequence::GetLine()
{
	return m_line;
}

void FLExecuter_CalcSequence::PushBack( IExecuter * p )
{
	m_vecSequence.push_back( p );
}


