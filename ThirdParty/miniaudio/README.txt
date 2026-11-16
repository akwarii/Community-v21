miniaudio 0.11.26 (https://github.com/mackron/miniaudio, tag 0.11.26), public domain or MIT-0 (see LICENSE).
miniaudio.h and stb_vorbis.c (from extras/, public domain or MIT, license at its end) are unmodified copies of the
release (git blob ids checked against the tag).
Plays the background music of the client (Source/GameSource/Common/FLMusicPlayer.cpp, behind Music.cpp): ogg through stb_vorbis, mp3 built in.
The implementation is compiled once in Source/GameSource/Common/FLMiniaudio.cpp. Replaces the Miles Sound System
(mss32.dll and its .asi codec plugins), which had no x64 build.
