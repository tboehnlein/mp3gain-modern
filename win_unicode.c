#ifdef WIN32

#include <windows.h>
#include <stdio.h>
#include <io.h>
#include <stdlib.h>

// Helper to convert UTF-8 char* to UTF-16 wchar_t*
static wchar_t* utf8_to_utf16(const char *utf8) {
    if (!utf8) return NULL;
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, NULL, 0);
    if (len == 0) return NULL;
    wchar_t *utf16 = (wchar_t *)malloc(len * sizeof(wchar_t));
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, utf16, len);
    return utf16;
}

FILE * mp3gain_fopen(const char *filename, const char *mode) {
    wchar_t *w_filename = utf8_to_utf16(filename);
    wchar_t *w_mode = utf8_to_utf16(mode);
    FILE *f = _wfopen(w_filename, w_mode);
    free(w_filename);
    free(w_mode);
    return f;
}

int mp3gain_remove(const char *filename) {
    wchar_t *w_filename = utf8_to_utf16(filename);
    int ret = _wremove(w_filename);
    free(w_filename);
    return ret;
}

int mp3gain_rename(const char *oldname, const char *newname) {
    wchar_t *w_oldname = utf8_to_utf16(oldname);
    wchar_t *w_newname = utf8_to_utf16(newname);
    int ret = _wrename(w_oldname, w_newname);
    free(w_oldname);
    free(w_newname);
    return ret;
}

int mp3gain_open(const char *filename, int oflag) {
    wchar_t *w_filename = utf8_to_utf16(filename);
    int ret = _wopen(w_filename, oflag);
    free(w_filename);
    return ret;
}

HANDLE mp3gain_CreateFile(const char *filename, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {
    wchar_t *w_filename = utf8_to_utf16(filename);
    HANDLE h = CreateFileW(w_filename, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
    free(w_filename);
    return h;
}

void init_win_unicode(int *argc, char ***argv) {
    SetConsoleOutputCP(CP_UTF8);
    int wargc;
    wchar_t **wargv = CommandLineToArgvW(GetCommandLineW(), &wargc);
    if (wargv) {
        char **utf8_argv = (char **)malloc(wargc * sizeof(char *));
        for (int i = 0; i < wargc; i++) {
            int len = WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, NULL, 0, NULL, NULL);
            utf8_argv[i] = (char *)malloc(len);
            WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, utf8_argv[i], len, NULL, NULL);
        }
        *argc = wargc;
        *argv = utf8_argv;
        LocalFree(wargv);
    }
}

#endif
