// Background music player of the versions before __VER 15 (Music2.cpp is the player from __VER 15 on).
// It started as the Miles sample player (MilesPly.C); the music now plays through miniaudio (FLMusicPlayer).
// The FMOD backend stays a switch.

#include "StdAfx.h"

#if __VER < 15 // __MUSIC2		//only when it is not music2

#define _MUSIC_LIB_MINIAUDIO	0		//use miniaudio
#define _MUSiC_LIB_FMOD		1		//use FMod Lib

#ifdef  __USE_SOUND_LIB_FMOD
#define __MUSIC_LIB  ( _MUSiC_LIB_FMOD )
#else
#define __MUSIC_LIB  ( _MUSIC_LIB_MINIAUDIO )
#endif

//-------------------------------------------------------------------------------------------
// miniaudio (FLMusicPlayer): the behaviour of the old Miles player is kept: a new track fades the current one out
// first (ProcessFadeMusic, called every frame), and a track started by id is locked until it ends.
//-------------------------------------------------------------------------------------------
#if ( __MUSIC_LIB == _MUSIC_LIB_MINIAUDIO )

#include "music.h"
#include "FLMusicPlayer.h"

CMusicMng g_MusicMng;

static BOOL g_bLockMusic;
static BOOL g_bEnableMusic = TRUE;
static TCHAR filename[128];

float g_fMusicVolume = 1.0f;
float g_fCurrentVolume;
BOOL g_bFadeOutMusic = FALSE;
int  g_nLoopCount;
TCHAR g_szFileName[64];

// starts lpszFileName, or the current track again when it is the same file (the Miles player replayed it)
static BOOL open_file( LPCTSTR lpszFileName, int nLoopCount )
{
	if( _tcscmp( lpszFileName, filename ) == 0 && FLMusicPlayer::HasTrack() )
		return FLMusicPlayer::Restart( nLoopCount ) ? TRUE : FALSE;

	// a file that cannot be opened is skipped and the current track keeps playing
	if( !FLMusicPlayer::Play( lpszFileName, nLoopCount ) )
		return FALSE;

	FLStrcpy( filename, _countof( filename ), lpszFileName );
	return TRUE;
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
BOOL PlayMusic_( LPCTSTR lpszFileName, int nLoopCount )
{
	if( g_bEnableMusic == FALSE )		// when there is no sound card or it is turned off
		return FALSE;
	// if music is playing and a request comes to play the same file as the one playing, cancel
	if( _tcscmp( lpszFileName, filename ) == 0 && IsPlayingMusic() )
		return FALSE;

	// if music is still playing, set it up to fade the volume down gradually.
	if( IsPlayingMusic() )
	{
		FLStrcpy( g_szFileName, _countof( g_szFileName ), lpszFileName );
		g_nLoopCount = nLoopCount;
		g_bFadeOutMusic = TRUE;
	}
	else
	if( open_file( lpszFileName, nLoopCount ) )
	{
		g_fCurrentVolume = g_fMusicVolume;
		FLMusicPlayer::SetVolume( g_fMusicVolume );
		g_bFadeOutMusic = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL PlayMusic( LPCTSTR lpszFileName, int nLoopCount )
{
	if( g_bLockMusic )
		return FALSE;
	return PlayMusic_( lpszFileName, nLoopCount );
}
// mainly to cut off a track smoothly when it is interrupted midway.
void ProcessFadeMusic()
{
	if( g_bFadeOutMusic )
	{
		g_fCurrentVolume -= 0.01f;
		FLMusicPlayer::SetVolume( g_fCurrentVolume > 0.0f ? g_fCurrentVolume : 0.0f );
		if( g_fCurrentVolume < 0.0f )
		{
		    StopMusic();
			g_bFadeOutMusic = FALSE;
			g_bLockMusic = FALSE;
			if( PlayMusic_( g_szFileName, g_nLoopCount ) )
				g_bLockMusic = TRUE;
			else
				FLMusicPlayer::SetVolume( g_fMusicVolume );		// skipped track: the next one plays at the normal volume
		}
	}
	else
	{
		if( !FLMusicPlayer::IsPlaying() )
			g_bLockMusic = FALSE;
	}
}
// once this function is called, any attempt to play other music is ignored.
// i.e. it guarantees the track plays to the end.
void LockMusic()
{
	g_bLockMusic = TRUE;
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
void StopMusic()
{
	FLMusicPlayer::Stop();
}
void SetVolume( FLOAT fVolume )
{
	if( fVolume > 1.0f )
		fVolume = 1.0f;

	g_fMusicVolume = fVolume;
	g_fCurrentVolume = fVolume;
	FLMusicPlayer::SetVolume( fVolume );
}
FLOAT GetVolume()
{
	return FLMusicPlayer::GetVolume();
}
BOOL IsPlayingMusic()
{
	if( g_bLockMusic )
		return TRUE;
	return FLMusicPlayer::IsPlaying() ? TRUE : FALSE;
}
BOOL IsStopMusic()
{
	if( g_bLockMusic )
		return FALSE;
	return FLMusicPlayer::IsPlaying() ? FALSE : TRUE;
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
	int iFModVolum = g_fMusicVolume * 255.0f;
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
		FLASSERT( 0 && "FSOUNT_Init failed" );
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

// CMusicMng (the music list, Audio/Music.csv) is in FLMusicPlayer.cpp, shared with Music2.cpp

#endif //#ifndef __MUSIC2
