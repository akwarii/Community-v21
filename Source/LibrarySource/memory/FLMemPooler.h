
#ifndef	__FLMEMPOOLER_H__
#define	__FLMEMPOOLER_H__

#include "FLMemoryCommon.h"

#include <list>


//#define DISABLE_MEMPOOLER 
//
//#ifdef DISABLE_MEMPOOLER
//
#define	MEMPOOLER_DECLARE( type )
#define	MEMPOOLER_IMPLEMENT( type, size )
#define	MEMPOOLER_DESTROY( type )	
//
//#else
//#define	MEMPOOLER_DECLARE( type )	\
//	static	FLMemPooler< type >*	s_pPool;	\
//	void*	operator new( size_t nSize )	{	return type::s_pPool->Alloc( nSize );	}	\
//	void	operator delete( void* pMem )	{	type::s_pPool->Free( reinterpret_cast< type* >( pMem ) );	}
//
//#define	MEMPOOLER_IMPLEMENT( type, size )	\
//	FLMemPooler< type >*	type::s_pPool = new FLMemPooler< type >( size )
//
//#define	MEMPOOLER_DESTROY( type )	\
//	SAFE_DELETE( type::s_pPool )

//#endif //DISABLE_MEMPOOLER


template< class T >
class	FLMemPooler
{
private:

//	struct	BlockNode
//		BlockNode*	pNext;
//
//#ifdef	_DEBUG
//		size_t		nSize;
//#endif
//
//		BlockNode()
//
//#ifdef	_DEBUG
//#endif
//
//
//
//	BlockNode*			m_pFreeList;
//
//	CRITICAL_SECTION	m_cs;

public:

	explicit FLMemPooler( int /*nNumOfBlock*/ ) 
		//:
		//m_nObjectBlockSize( sizeof( BlockNode ) + sizeof( T ) ),
		//m_nNumOfBlock( nNumOfBlock )
	{

	}

	~FLMemPooler()
	{

	}

//	Operations
	T*		Alloc()
	{
		return new T;
//
//
//
//
//
//#ifdef	_DEBUG
//#endif
//
//
//
//
	}
	T*		Alloc( size_t /*nSize*/ )
	{
		return Alloc();
	}

	void	Free( T* lpMem )
	{
		delete lpMem;





		//	//	mulcom	BEGIN100422	Initialize memory pool
		//	//	mulcom	END100422	Initialize memory pool

	}

	int		GetAllocCount()	const
	{
		return 0;


	}

	int		GetFreeCount()	const
	{
		return 0;





	}

private:

	// no copy
	FLMemPooler( const FLMemPooler< T >& );
	const FLMemPooler< T >&	operator=( const FLMemPooler< T >& );

	bool	Grow()
	{
		return true;




	}

	void	Destroy()
	{


	}
};

#endif