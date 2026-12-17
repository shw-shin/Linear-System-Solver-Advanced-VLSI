@echo off
rem Compile-only check of kernel.cu outside Visual Studio (Release-like flags).
rem The reported results come from the Visual Studio 2026 "CUDA 13.3 Runtime"
rem project, Release | x64; this script is only a quick compile check.
rem
rem Note (2026-12-05): CUDA 13.3 cudafe++ crashes (0xC0000005) with MSVC
rem 14.52.37025 (current VS 2026 toolset), even on the Project 1 reference
rem kernel. MSVC 14.44 from VS 2022 compiles cleanly, so this check uses it.
rem
rem Usage: check_build.bat [output_dir]   (default: .\build_check)
setlocal
set "SRC=%~dp0"
set "OUT=%~1"
if "%OUT%"=="" set "OUT=%SRC%build_check"
if not exist "%OUT%" mkdir "%OUT%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.3\bin\nvcc.exe" -gencode=arch=compute_75,code=\"sm_75,compute_75\" --use-local-env -x cu --machine 64 -cudart static -DWIN32 -DWIN64 -DNDEBUG -D_CONSOLE -D_MBCS -Xcompiler "/EHsc /W3 /nologo /O2 /FS /MD /wd4819" -o "%OUT%\p6_gpu.exe" "%SRC%kernel.cu"
exit /b %ERRORLEVEL%
