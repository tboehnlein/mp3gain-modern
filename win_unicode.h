#ifndef WIN_UNICODE_H
#define WIN_UNICODE_H

#ifdef WIN32

#include <stdio.h>
#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

FILE * mp3gain_fopen(const char *filename, const char *mode);
int mp3gain_remove(const char *filename);
int mp3gain_rename(const char *oldname, const char *newname);
int mp3gain_open(const char *filename, int oflag);
HANDLE mp3gain_CreateFile(const char *filename, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);

void init_win_unicode(int *argc, char ***argv);

#ifdef __cplusplus
}
#endif

#undef fopen
#define fopen mp3gain_fopen

#undef remove
#define remove mp3gain_remove

#undef rename
#define rename mp3gain_rename

#undef _open
#define _open mp3gain_open

#undef CreateFile
#define CreateFile mp3gain_CreateFile

#else

#define init_win_unicode(argc, argv)

#endif /* WIN32 */

#endif /* WIN_UNICODE_H */
