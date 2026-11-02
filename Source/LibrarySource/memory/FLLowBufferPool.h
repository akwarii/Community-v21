
#ifndef	__FLLOWBUFFERPOOL_H__
#define	__FLLOWBUFFERPOOL_H__


#include "FLMemoryCommon.h"
#include "FLMemPooler.h"
#include "FLHeapMng.h"


template< std::size_t nFixedSize, std::size_t nFixedCount >
class	FLLowBufferPool
{
private:

	//struct	T_FIXED_BUFFER

public:

	FLLowBufferPool()
//		: m_cPool( nFixedCount )
	{
	}
	~FLLowBufferPool()
	{
	}

	LPBYTE	Alloc( size_t nSize )
	{
		return new BYTE[ nSize ];

	}

	void	Free( LPBYTE pData, size_t /*nSize*/ )
	{
		delete pData;
	}

private:


//	FLHeapMng	m_cHeap;
//	FIXED_POOL	m_cPool;

};





#endif
