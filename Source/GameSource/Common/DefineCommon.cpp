
// date : 2009/08/05
// gmpbigsun : for dynamic MPU

#include "StdAfx.h"
#include "DefineCommon.h"

// global for server and client----------------------------------------------------

//MPU
const int		 OLD_MPU = 4 ;						// gmpbigsun : previous MPU value
int				 g_MPU = OLD_MPU;					// 09_08_04 If there is no value loaded from the "wld" file, use the previous value.
//-----------------------------------------------------------

