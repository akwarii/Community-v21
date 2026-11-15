
// Background music player (ogg and mp3). Default backend: miniaudio (ThirdParty/miniaudio, implementation in
// FLMiniaudio.cpp); it replaced the Miles Sound System (32-bit only, proprietary). The FMOD backend stays a switch.

#include "StdAfx.h"
#include "FLTable.h"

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
#include <miniaudio/miniaudio.h>

CMusicMng g_MusicMng;

static BOOL g_bEnableMusic = TRUE;
static TCHAR g_filename[128];
static float g_fMusicVolume = 1.0f;

static ma_engine g_Engine;			// the playback device and mixer
static bool g_bEngine = false;		// false: no audio device, music stays silent
static ma_sound g_Sound;			// the current track, streamed from its file
static bool g_bSound = false;

static void CloseMusicStream()
{
	if( g_bSound )
	{
		ma_sound_uninit( &g_Sound );
		g_bSound = false;
	}
}

BOOL PlayMusic_( LPCTSTR lpszFileName, int nLoopCount )
{
	// as with Miles: once a file failed to open, music stays off for the session
	static BOOL sFORCELOCK = FALSE;

	if( sFORCELOCK )
		return FALSE;

	if( !g_bEngine )
		return FALSE;

	if( g_bEnableMusic == FALSE )		// when there is no sound card or it is turned off
		return FALSE;

	if( _tcscmp( lpszFileName, g_filename ) == 0 && IsPlayingMusic() )
		return FALSE;

	CloseMusicStream();

	FLStrcpy( g_filename, _countof( g_filename ), lpszFileName );

	const ma_result eResult = ma_sound_init_from_file( &g_Engine, g_filename, MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL, &g_Sound );
	if( eResult != MA_SUCCESS )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Music: cannot open %s (%s), music is off for this session" ), g_filename, ma_result_description( eResult ) );
		sFORCELOCK = TRUE;
		return FALSE;
	}
	g_bSound = true;

	// loop count as Miles counted it: 0 (or less) = endless, otherwise the track plays once (every caller passes 1)
	ma_sound_set_looping( &g_Sound, nLoopCount <= 0 ? MA_TRUE : MA_FALSE );
	ma_sound_start( &g_Sound );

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
	if( !g_bSound )
		return;

	ma_sound_stop( &g_Sound );		// pauses; the next PlayMusic reopens the track
}

void SetVolume( FLOAT fVolume )
{
	g_fMusicVolume = fVolume;

	// the master volume of the music device (sound effects use DirectSound), linear 0.0 ~ 1.0 like Miles
	if( g_bEngine )
		ma_engine_set_volume( &g_Engine, g_fMusicVolume );
}

FLOAT GetVolume()
{
	return g_fMusicVolume;
}

BOOL IsPlayingMusic()
{
	if( !g_bSound )
		return FALSE;

	return ma_sound_is_playing( &g_Sound ) ? TRUE : FALSE;
}

BOOL IsStopMusic()
{
	if( !g_bSound )
		return TRUE;

	return ma_sound_is_playing( &g_Sound ) ? FALSE : TRUE;
}

void InitCustomSound( BOOL bEnable )
{
	g_bEnableMusic = bEnable;

	const ma_result eResult = ma_engine_init( NULL, &g_Engine );
	g_bEngine = ( eResult == MA_SUCCESS );
	if( !g_bEngine )
	{
#ifdef __BUILD_FOR_MSGBOX
#else
		MessageBox( 0, ma_result_description( eResult ), "Music initialize error", MB_OK );
#endif
		FLERROR_LOG( PROGRAM_NAME, _T( "ma_engine_init error (%s), Music init error" ), ma_result_description( eResult ) );
	}
}

void UnInitCustomSound()
{
	CloseMusicStream();
	if( g_bEngine )
	{
		ma_engine_uninit( &g_Engine );
		g_bEngine = false;
	}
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

BOOL CMusicMng::LoadScript( LPCTSTR lpszFileName )
{
	// Audio/Music.csv: id (BGM_ symbol), file in Assets/Music
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "id", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "file", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "note", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	MUSIC music;
	for( const FLRow& kRow : kTable )
	{
		FLStrcpy( music.szMusicFileName, _countof( music.szMusicFileName ), MakePath( DIR_MUSIC, kRow.String( "file" ).c_str() ) );
		m_aMusic.SetAt( kRow.Symbol( "id" ), &music );
	}
	m_aMusic.Optimize();

	return TRUE;
}

LPTSTR CMusicMng::GetFileName( DWORD dwId )
{
	MUSIC* pMusic = m_aMusic.GetAt( dwId );
	if( pMusic )
		return (LPTSTR)pMusic->szMusicFileName;
	return "";
}
