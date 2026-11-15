#ifndef __FLMUSICPLAYER_H__
#define __FLMUSICPLAYER_H__

// The background music device of the client (miniaudio, ThirdParty/miniaudio): one streamed track at a time.
// Used by the two music front ends, Music2.cpp (__VER >= 15) and Music.cpp (older versions).
namespace FLMusicPlayer {

bool Init();     // opens the default playback device; false: no device, music stays silent
void Uninit();
bool IsReady();  // the device is open

// Opens and starts a track (loop count as Miles counted it: 0 or less = endless, otherwise once).
// A file that cannot be opened is skipped: the current track keeps playing and the failure is logged once per file.
bool Play(const char *szFileName, int nLoopCount);
bool Restart(int nLoopCount);  // the current track from its start
void Stop();                   // pauses the current track
bool IsPlaying();
bool HasTrack();

void SetVolume(float fVolume);  // master volume of the music (sound effects use DirectSound), linear 0.0 ~ 1.0
float GetVolume();

} // namespace FLMusicPlayer

#endif
