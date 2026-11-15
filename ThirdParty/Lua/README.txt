Lua 5.5.1 (https://www.lua.org/ftp/lua-5.5.1.tar.gz, 2026-07-24, sha256
1c4b4068d67061f2a2231ad2b5422e77acea1487ea9890f6320af614f4373dce), MIT license (copyright notice at the end of src/lua.h).
src/ is the unmodified src folder of the release without its Makefile.
Built by Source/LibrarySource/lua/lua80.vcxproj (every .c except lua.c and luac.c) into FLLua.lib, x64 and Win32;
used through Source/GameSource/Common/LuaBase.h (servers and client) and sfxbase.cpp (client).
The game scripts are Data/Resource/Lua/*.lua. Lua 5.5 differences that matter for them: `global` is a reserved word and
the control variable of a for loop is read-only.
