#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__
#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif
#define	__VER	19

#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

#define		__SERVER					// define to avoid building client-only code

// Network settings
#define		__NETWORK_MASSIVE


#define		__MAP_SIZE					// Because of CServerdesc usage



#if	  defined(__INTERNALSERVER)			// Internal office test server

	#define		__GUILDVOTE				// Guild vote (TODO what is this one?)

#elif defined(__MAINSERVER)				// External live server

#endif	// end - define per server type 


#endif
