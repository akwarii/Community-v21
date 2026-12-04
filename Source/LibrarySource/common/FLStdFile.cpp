
#include "FLStdFile.h"



FILE*	FLStdFileOpen( const TCHAR* szFileName, const TCHAR* szMode )
{
	FILE* pFile = NULL;
	if( szFileName != NULL && szMode != NULL )
	{
		if( ::_tfopen_s( &pFile, szFileName, szMode ) != 0 )
		{
			return NULL;
		}
	}

	return pFile;
}
