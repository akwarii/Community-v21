// Background music of the client (ogg and mp3 from Assets/Music, list in Audio/Music.csv): the Music.h interface on
// top of FLMusicPlayer (miniaudio). Before __VER 15 the player also fades the current track out before the next one
// and locks a track started by id until it ends; from __VER 15 on a new track replaces the current one at once.

#include "StdAfx.h"
#include "Music.h"
#include "FLMusicPlayer.h"

CMusicMng g_MusicMng;

static BOOL g_bEnableMusic = TRUE;
static TCHAR g_szCurrent[128];		// file of the current track
static float g_fMusicVolume = 1.0f;

#if __VER < 15
static BOOL g_bLockMusic = FALSE;		// the current track plays to its end, other requests are ignored
static BOOL g_bFadeOutMusic = FALSE;	// the current track is fading out before g_szNext starts
static float g_fCurrentVolume = 1.0f;
static TCHAR g_szNext[128];
static int g_nNextLoopCount = 1;
#endif

// starts a track; a file that cannot be opened is skipped and the current track keeps playing
static BOOL StartTrack( LPCTSTR lpszFileName, int nLoopCount )
{
#if __VER < 15
	if( _tcscmp( lpszFileName, g_szCurrent ) == 0 && FLMusicPlayer::HasTrack() )
		return FLMusicPlayer::Restart( nLoopCount ) ? TRUE : FALSE;		// the same file plays again from its start
#endif
	if( !FLMusicPlayer::Play( lpszFileName, nLoopCount ) )
		return FALSE;

	FLStrcpy( g_szCurrent, _countof( g_szCurrent ), lpszFileName );
	return TRUE;
}

static BOOL PlayMusic_( LPCTSTR lpszFileName, int nLoopCount )
{
	if( !FLMusicPlayer::IsReady() )
		return FALSE;

	if( g_bEnableMusic == FALSE )		// when there is no sound card or it is turned off
		return FALSE;

	// the requested file is the one playing
	if( _tcscmp( lpszFileName, g_szCurrent ) == 0 && IsPlayingMusic() )
		return FALSE;

#if __VER < 15
	// a track is playing: fade it out first, ProcessFadeMusic starts the new one
	if( IsPlayingMusic() )
	{
		FLStrcpy( g_szNext, _countof( g_szNext ), lpszFileName );
		g_nNextLoopCount = nLoopCount;
		g_bFadeOutMusic = TRUE;
		return FALSE;
	}
#endif

	if( !StartTrack( lpszFileName, nLoopCount ) )
		return FALSE;

#if __VER < 15
	g_fCurrentVolume = g_fMusicVolume;
	g_bFadeOutMusic = FALSE;
#endif
	FLMusicPlayer::SetVolume( g_fMusicVolume );		// volume back to original
	return TRUE;
}

BOOL PlayMusic( LPCTSTR lpszFileName, int nLoopCount )
{
#if __VER < 15
	if( g_bLockMusic )
		return FALSE;
#endif
	return PlayMusic_( lpszFileName, nLoopCount );
}

BOOL PlayMusic( DWORD dwIdMusic, int nLoopCount )
{
	if( dwIdMusic == NULL_ID || dwIdMusic == 0 ) //BGM_NONE )
		return FALSE;
	LPTSTR lpFileName = g_MusicMng.GetFileName( dwIdMusic );
	if( lpFileName[ 0 ] == 0 )
		return FALSE;

#if __VER < 15
	g_bLockMusic = FALSE;
	if( PlayMusic( lpFileName, nLoopCount ) )
	{
		g_bLockMusic = TRUE;
		return TRUE;
	}
	return FALSE;
#else
	return PlayMusic( lpFileName, nLoopCount );
#endif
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

// called every frame
void ProcessFadeMusic()
{
#if __VER < 15
	if( g_bFadeOutMusic )
	{
		g_fCurrentVolume -= 0.01f;
		FLMusicPlayer::SetVolume( g_fCurrentVolume > 0.0f ? g_fCurrentVolume : 0.0f );
		if( g_fCurrentVolume < 0.0f )
		{
			StopMusic();
			g_bFadeOutMusic = FALSE;
			g_bLockMusic = FALSE;
			if( PlayMusic_( g_szNext, g_nNextLoopCount ) )
				g_bLockMusic = TRUE;
			else
				FLMusicPlayer::SetVolume( g_fMusicVolume );		// skipped track: the next one plays at the normal volume
		}
	}
	else if( !FLMusicPlayer::IsPlaying() )
	{
		g_bLockMusic = FALSE;
	}
#endif
}

// once called, other music requests are ignored until the current track ends (before __VER 15 only)
void LockMusic()
{
#if __VER < 15
	g_bLockMusic = TRUE;
#endif
}

void StopMusic()
{
	FLMusicPlayer::Stop();		// pauses; the next PlayMusic starts a track again
}

void SetVolume( FLOAT fVolume )
{
	if( fVolume > 1.0f )
		fVolume = 1.0f;

	g_fMusicVolume = fVolume;
#if __VER < 15
	g_fCurrentVolume = fVolume;
#endif
	FLMusicPlayer::SetVolume( fVolume );
}

FLOAT GetVolume()
{
	return g_fMusicVolume;
}

BOOL IsPlayingMusic()
{
#if __VER < 15
	if( g_bLockMusic )
		return TRUE;
#endif
	return FLMusicPlayer::IsPlaying() ? TRUE : FALSE;
}

BOOL IsStopMusic()
{
	return IsPlayingMusic() ? FALSE : TRUE;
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

// CMusicMng (the music list, Audio/Music.csv) is in FLMusicPlayer.cpp
