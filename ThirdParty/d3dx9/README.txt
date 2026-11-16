D3DX9 (the Direct3D 9 utility library), from Microsoft's NuGet package Microsoft.DXSDK.D3DX 9.29.952.8
https://www.nuget.org/packages/Microsoft.DXSDK.D3DX/9.29.952.8
Package file microsoft.dxsdk.d3dx.9.29.952.8.nupkg, 9,833,468 bytes,
SHA-256 EAD0906AE8A26C18A7525DA7490127A2110F7C58F18293738283E30E97C6EA4B; the DLLs carry a valid Microsoft Authenticode signature.
It is the same build as the legacy DirectX SDK (June 2010); D3DX is deprecated and will be replaced (DirectXMath, D3D11) after the x64 port.

Kept from the package (unmodified, release build only):
  include/          the d3dx9*.h headers and d3dx9math.inl (from build/native/include)
  x86/, x64/        d3dx9.lib (build/native/release/lib/<arch>) and the runtime DLLs D3DX9_43.dll and D3DCompiler_43.dll
                    (build/native/release/bin/<arch>); D3DX loads D3DCompiler_43.dll when it compiles the .fx effects
                    (the glare/blur effect; today unused: HwOption.cpp forces bloom off, so that path is not tested)
  LICENSE.txt, NOTICE.md
The D3DX10/D3DX11 files and the debug DLLs (not redistributable) are left out.

Everything else of DirectX (d3d9, dsound, dxguid, DirectShow headers and libs) comes from the Windows SDK.
build.ps1 copies D3DX9_43.dll and D3DCompiler_43.dll next to Neuz.exe and the servers, so players and servers
do not need the DirectX End-User Runtime; the package licence allows shipping these two release DLLs unmodified
with the application (LICENSE.txt section 3, README of the package).
