#ifndef __FLNONCOPYABLE_H__
#define __FLNONCOPYABLE_H__

// Base class of types that must not be copied (replaces boost::noncopyable).
class FLNonCopyable
{
protected:
	FLNonCopyable() = default;
	~FLNonCopyable() = default;

public:
	FLNonCopyable( const FLNonCopyable& ) = delete;
	FLNonCopyable& operator=( const FLNonCopyable& ) = delete;
};

#endif	// __FLNONCOPYABLE_H__
