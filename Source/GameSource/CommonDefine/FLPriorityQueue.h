#ifndef __FLPRIORITYQUEUE_H__
#define __FLPRIORITYQUEUE_H__

#include "../CommonDefine/FLRing.hpp"
#include <type_traits>


//For performance, _Type can only be received as a pointer type

template < class _Key, class _Ptr >		//A DELETER is needed~
class FLPriorityQueue
{
	static_assert( std::is_pointer< _Ptr >::value, "_Ptr must be a pointer type" );

public:
	struct FLNode : public FLRing< FLNode >::FLNode
	{
		friend FLPriorityQueue;
	public:
	//	FLNode() {}
	//	virtual ~FLNode()	{}

	private:
		_Key				key;
	};

public:
	FLPriorityQueue();
	virtual ~FLPriorityQueue();

	void					Push( const _Key key, const _Ptr & t );
	BOOL					PopFront( _Key & o_key, _Ptr & o_t );
	BOOL					Top( _Key & o_key, _Ptr & o_t );

private:
	typedef					FLRing< FLNode >		List;

	List					m_list;
};



#endif //__FLPRIORITYQUEUE_H__
