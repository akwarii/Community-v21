#include "StdAfx.h"



#include "FLLFH.h"



FLLFH::FLLFH()
{
}

FLLFH::~FLLFH()
{

}

FLLFH & FLLFH::GetInstance()
{
	static FLLFH s_LFH;
	return s_LFH;
}


void FLLFH::Install()
{

	//HANDLE hHeapArray[ MAX_HEAP_HANDLE ];


}

