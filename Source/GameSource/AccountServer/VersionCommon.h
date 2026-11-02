#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__
#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif
#define	__VER	19

#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

// Common settings

#define		__SERVER			// define to avoid building client-only code



#if	  defined(__INTERNALSERVER)	// Internal office test server


#elif defined(__MAINSERVER)		// External live server


#endif	// end - define per server type

#endif	// __VERSION_COMMON_H__
