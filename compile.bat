@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
cl.exe /O2 /MD /openmp /D HAVE_MEMCPY /D WIN32 /I. /ImpglibDBL mp3gain.c apetag.c id3tag.c gain_analysis.c rg_error.c win_unicode.c mpglibDBL/common.c mpglibDBL/dct64_i386.c mpglibDBL/decode_i386.c mpglibDBL/interface.c mpglibDBL/layer3.c mpglibDBL/tabinit.c /link Shell32.lib User32.lib /out:mp3gain.exe
