#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__
#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif
#define	__VER	21

#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

#define		__SERVER				// Define to avoid building client-only code

#define		__NETWORK_DOS
#define		__NETWORK_MASSIVE



#if	  defined(__INTERNALSERVER)	// Internal office test server


#elif defined(__MAINSERVER)		// External live server

#endif	// end - defines per server type


#endif

