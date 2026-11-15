#include "StdAfx.h"
#include "FLMusicPlayer.h"
#include "Music.h"
#include "FLTable.h"
#include <miniaudio/miniaudio.h>
#include <set>
#include <string>

namespace {

ma_engine g_kEngine;     // the playback device and mixer
bool g_bEngine = false;

// Two slots: the next track is opened in the free one, so a file that fails to open leaves the current track alone.
// A ma_sound is linked into the engine's node graph by address, so it is never copied or moved once initialised.
ma_sound g_akSound[2];
bool g_abSound[2] = {false, false};
int g_nCurrent = -1;  // index of the current track, -1: none

std::set<std::string> g_setFailed;  // files already reported as missing or unreadable

void Close(int nSlot) {
  if (g_abSound[nSlot]) {
    ma_sound_uninit(&g_akSound[nSlot]);
    g_abSound[nSlot] = false;
  }
}

void Start(int nSlot, int nLoopCount) {
  ma_sound_set_looping(&g_akSound[nSlot], nLoopCount <= 0 ? MA_TRUE : MA_FALSE);
  ma_sound_start(&g_akSound[nSlot]);
}

} // namespace

namespace FLMusicPlayer {

bool Init() {
  if (g_bEngine)
    return true;
  const ma_result eResult = ma_engine_init(NULL, &g_kEngine);
  g_bEngine = (eResult == MA_SUCCESS);
  if (!g_bEngine) {
#ifdef __BUILD_FOR_MSGBOX
#else
    MessageBox(0, ma_result_description(eResult), "Music initialize error", MB_OK);
#endif
    FLERROR_LOG(PROGRAM_NAME, _T( "ma_engine_init error (%s), Music init error" ), ma_result_description(eResult));
  }
  return g_bEngine;
}

void Uninit() {
  Close(0);
  Close(1);
  g_nCurrent = -1;
  if (g_bEngine) {
    ma_engine_uninit(&g_kEngine);
    g_bEngine = false;
  }
}

bool IsReady() { return g_bEngine; }

bool Play(const char *szFileName, int nLoopCount) {
  if (!g_bEngine || szFileName == NULL || szFileName[0] == '\0')
    return false;
  if (g_setFailed.count(szFileName) != 0)
    return false;

  const int nSlot = (g_nCurrent == 0) ? 1 : 0;
  Close(nSlot);
  const ma_result eResult = ma_sound_init_from_file(&g_kEngine, szFileName, MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL, &g_akSound[nSlot]);
  if (eResult != MA_SUCCESS) {
    g_setFailed.insert(szFileName);
    FLERROR_LOG(PROGRAM_NAME, _T( "Music: cannot open %s (%s), track skipped" ), szFileName, ma_result_description(eResult));
    return false;
  }
  g_abSound[nSlot] = true;

  if (g_nCurrent >= 0)
    Close(g_nCurrent);
  g_nCurrent = nSlot;
  Start(nSlot, nLoopCount);
  return true;
}

bool Restart(int nLoopCount) {
  if (g_nCurrent < 0)
    return false;
  ma_sound_seek_to_pcm_frame(&g_akSound[g_nCurrent], 0);
  Start(g_nCurrent, nLoopCount);
  return true;
}

void Stop() {
  if (g_nCurrent >= 0)
    ma_sound_stop(&g_akSound[g_nCurrent]);
}

bool IsPlaying() { return g_nCurrent >= 0 && ma_sound_is_playing(&g_akSound[g_nCurrent]) == MA_TRUE; }

bool HasTrack() { return g_nCurrent >= 0; }

void SetVolume(float fVolume) {
  if (g_bEngine)
    ma_engine_set_volume(&g_kEngine, fVolume);
}

float GetVolume() { return g_bEngine ? ma_engine_get_volume(&g_kEngine) : 0.0f; }

} // namespace FLMusicPlayer

// The music list (both players)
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
