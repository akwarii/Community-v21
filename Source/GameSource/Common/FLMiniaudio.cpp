// The miniaudio implementation (ThirdParty/miniaudio), with Ogg Vorbis through stb_vorbis.
// Compiled on its own: no precompiled header, warnings off (third-party code). Used by FLMusicPlayer.cpp.

// stb_vorbis declarations first: miniaudio enables its Vorbis decoder when it sees them
#define STB_VORBIS_HEADER_ONLY
#include <miniaudio/stb_vorbis.c>

#define MA_NO_GENERATION
#define MA_NO_ENCODING
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio/miniaudio.h>

// then the stb_vorbis implementation
#undef STB_VORBIS_HEADER_ONLY
#include <miniaudio/stb_vorbis.c>
