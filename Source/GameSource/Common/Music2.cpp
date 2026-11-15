
// Background music player (ogg and mp3) for __VER >= 15; older versions use Music.cpp. Default backend: miniaudio
// through FLMusicPlayer (it replaced the Miles Sound System, 32-bit only and proprietary). The FMOD backend stays a switch.

#include "StdAfx.h"

#if __VER >= 15	// Music.cpp is the player of the older versions

#define _MUSIC_LIB_MINIAUDIO	0		//use miniaudio
#define _MUSiC_LIB_FMOD		1		//use FMod Lib

#ifdef  __USE_SOUND_LIB_FMOD
#define __MUSIC_LIB  ( _MUSiC_LIB_FMOD )
#else
#define __MUSIC_LIB  ( _MUSIC_LIB_MINIAUDIO )
#endif

//-------------------------------------------------------------------------------------------
// miniaudio
//-------------------------------------------------------------------------------------------
#if ( __MUSIC_LIB == _MUSIC_LIB_MINIAUDIO )

#include "Music.h"
#include "FLMusicPlayer.h"

CMusicMng g_MusicMng;

static BOOL g_bEnableMusic = TRUE;
static TCHAR g_filename[128];
static float g_fMusicVolume = 1.0f;

BOOL PlayMusic_( LPCTSTR lpszFileName, int nLoopCount )
{
	if( !FLMusicPlayer::IsReady() )
		return FALSE;

	if( g_bEnableMusic == FALSE )		// when there is no sound card or it is turned off
		return FALSE;

	if( _tcscmp( lpszFileName, g_filename ) == 0 && IsPlayingMusic() )
		return FALSE;

	// a file that cannot be opened is skipped and the current track keeps playing (Miles muted the music for the session)
	if( !FLMusicPlayer::Play( lpszFileName, nLoopCount ) )
		return FALSE;

	FLStrcpy( g_filename, _countof( g_filename ), lpszFileName );

	// volume back to original
	SetVolume( g_fMusicVolume );

	return TRUE;
}


void ProcessFadeMusic()
{
}

BOOL PlayMusic( LPCTSTR lpszFileName, int nLoopCount )
{
	return PlayMusic_( lpszFileName, nLoopCount );
}

BOOL PlayMusic( DWORD dwIdMusic, int nLoopCount )
{
	if( dwIdMusic == NULL_ID || dwIdMusic == 0 ) //BGM_NONE )
		return FALSE;
	LPTSTR lpFileName = g_MusicMng.GetFileName( dwIdMusic );
	if( lpFileName[ 0 ] )
	{
		if( PlayMusic( lpFileName, nLoopCount ) )
			return TRUE;
	}
	return FALSE;
}

BOOL PlayBGM( DWORD dwIdMusic )
{
	if( dwIdMusic == NULL_ID || dwIdMusic == 0 ) //BGM_NONE )
		return FALSE;
	LPTSTR lpFileName = g_MusicMng.GetFileName( dwIdMusic );
	if( lpFileName[ 0 ] )
		return PlayMusic( lpFileName, 1 );

	return FALSE;
}

void LockMusic()
{
}

void StopMusic()
{
	FLMusicPlayer::Stop();		// pauses; the next PlayMusic reopens the track
}

void SetVolume( FLOAT fVolume )
{
	g_fMusicVolume = fVolume;
	FLMusicPlayer::SetVolume( g_fMusicVolume );
}

FLOAT GetVolume()
{
	return g_fMusicVolume;
}

BOOL IsPlayingMusic()
{
	return FLMusicPlayer::IsPlaying() ? TRUE : FALSE;
}

BOOL IsStopMusic()
{
	return FLMusicPlayer::IsPlaying() ? FALSE : TRUE;
}

void InitCustomSound( BOOL bEnable )
{
	g_bEnableMusic = bEnable;
	FLMusicPlayer::Init();
}

void UnInitCustomSound()
{
	FLMusicPlayer::Uninit();
}

#elif ( __MUSIC_LIB == _MUSiC_LIB_FMOD )

//------------------------------------------------------------------------------------------------------------------------------
// FMOD here
// gmpbigsun : FMOD , keep the existing Sound Interface as is
//------------------------------------------------------------------------------------------------------------------------------

#include <fmod/fmod.h>
#include <fmod/fmoddyn.h>
#include <fmod/fmod_errors.h>

#pragma comment ( lib, "fmodvc.lib" )

CMusicMng g_MusicMng;

static BOOL g_bLockMusic = FALSE;
static BOOL g_bEnableMusic = TRUE;
static BOOL g_bFadeOutMusic = FALSE;
static float g_fMusicVolume = 1.0f;

struct FModData
{
	FModData( ) { _stream = NULL; _iChannel = -1; }
	FSOUND_STREAM* _stream;
	std::string _filename;
	int _iChannel;
};

FModData g_FModData;		// since there is no need to play 2 or more BGM tracks at the same time...


void ProcessFadeMusic()
{
	// is this feature needed?
/*	static CTime kOldTime;
	static bool bFirst = true;
	if( g_bFadeOutMusic )
	{
		if( bFirst )
		{
			kOldTime = CTime::GetCurrentTime( );
			bFirst = false;
		}

		CTime kCurTime = CTime::GetCurrentTime( );
		CTime kDelta = kCurTime - kOldTime;

		FLOAT fVol = GetVolume( );
		fVol -= ( kDelta * kDelta.GetSecond( ) );

		if( fVol <= 0.0f )
		{
			//ok finished the processing
			g_bFadeOutMusic = FALSE
			bFirst = true;
		}else
	} */
}

BOOL PlayMusic_( LPCTSTR lpszFileName, int nLoopCount )
{
	if( g_bEnableMusic == FALSE )		// when there is no sound card or it is turned off
		return FALSE;

	// if a Stream is already loaded..
	if( g_FModData._stream )
	{
		if( g_FModData._filename == string( lpszFileName ) && IsPlayingMusic( ) )
			return FALSE;
	}

	// remove!
	FSOUND_Stream_Close( g_FModData._stream );

	// switch to the new stream!
	g_FModData._stream = FSOUND_Stream_Open( lpszFileName,  FSOUND_NORMAL | FSOUND_MPEGACCURATE, 0, 0);
	if( !g_FModData._stream )
	{
		FLASSERT( g_FModData._stream && "cannot find music file!!" );
		return FALSE;
	}

	g_FModData._filename = string( lpszFileName );

	// Loop!
	FLASSERT( nLoopCount > -1 );
	if( nLoopCount > 0 )
		FSOUND_Stream_SetLoopCount( g_FModData._stream, nLoopCount );

	g_FModData._iChannel = FSOUND_Stream_Play( FSOUND_FREE, g_FModData._stream );

	// volume back to original
	SetVolume( g_fMusicVolume );

	return FALSE;
}

BOOL PlayMusic( LPCTSTR lpszFileName, int nLoopCount )
{
	if( g_bLockMusic )
		return FALSE;
	return PlayMusic_( lpszFileName, nLoopCount );
}

BOOL PlayMusic( DWORD dwIdMusic, int nLoopCount )
{
	if( dwIdMusic == NULL_ID || dwIdMusic == 0 ) //BGM_NONE )
		return FALSE;
	LPTSTR lpFileName = g_MusicMng.GetFileName( dwIdMusic );
	if( lpFileName[ 0 ] )
	{
		g_bLockMusic = FALSE;
		if( PlayMusic( lpFileName, nLoopCount ) )
		{
			g_bLockMusic = TRUE;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL PlayBGM( DWORD dwIdMusic )
{
	if( dwIdMusic == NULL_ID || dwIdMusic == 0 ) //BGM_NONE )
		return FALSE;
	LPTSTR lpFileName = g_MusicMng.GetFileName( dwIdMusic );
	if( lpFileName[ 0 ] )
		return PlayMusic( lpFileName, 1 );

	return FALSE;
}

void LockMusic()
{
	g_bLockMusic = TRUE;
}

void StopMusic()
{
	FSOUND_StopSound( g_FModData._iChannel );
}

void SetVolume( FLOAT fVolume )
{
	g_fMusicVolume = fVolume;	//Miles uses 0.0 ~ 1.0f, so this value must be multiplied by 255 to get the actual FMOD volume value.
	int iFModVolum = int( g_fMusicVolume * 255.0f );
	FSOUND_SetVolume( g_FModData._iChannel, iFModVolum );
}

FLOAT GetVolume()
{
	return g_fMusicVolume;
}

BOOL IsPlayingMusic()
{
	return FSOUND_IsPlaying( g_FModData._iChannel );
}

BOOL IsStopMusic()
{
	if( g_FModData._iChannel == -1 )
		return TRUE;

	return ( !FSOUND_IsPlaying( g_FModData._iChannel ) );
}

void InitCustomSound( BOOL bEnable )
{
	g_bEnableMusic = bEnable;

	if (FSOUND_GetVersion() < FMOD_VERSION)
	{
		FLASSERT( 0 );
		UnInitCustomSound( );
		return;
	}

	if (!FSOUND_Init(44100, 32, FSOUND_NONBLOCKING ))
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "FSOUND_Init failed" ) );
		UnInitCustomSound( );
		return;
	}

	FSOUND_Stream_SetBufferSize(1000);
}

void UnInitCustomSound()
{
	FSOUND_Stream_Close( g_FModData._stream );

	FSOUND_Close();
}

#endif

// CMusicMng (the music list, Audio/Music.csv) is in FLMusicPlayer.cpp, shared with Music.cpp

#endif // __VER >= 15
