#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__
#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif
#define	__VER	19

#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

#define		__SERVER				// define to avoid building client-only code


#define		__MAP_SIZE						
#define		__LAYER_1015			// Dynamic object layer TODO not used by client



#if	  defined(__INTERNALSERVER)		// Internal office test server

	#define		__GUILDVOTE			// Guild vote 


#elif defined(__MAINSERVER)			// External live server

#endif	// end - defines per server type 


#endif


