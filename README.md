# MP3Gain-C-MT (Modernized)

This is a heavily modernized fork of the classic open-source `mp3gain` C engine. The original `mp3gain` engine was single-threaded and lacked support for Unicode file paths on Windows. This project completely revamps the engine to support modern CPU architectures and international characters.

## Major Upgrades

1. **Native Parallel Multi-threading (OpenMP)**
   - The original MP3 decoder (`mpglib`) utilized static memory buffers that were completely unsafe for parallel processing.
   - We removed the `static` constraints from the `hybridIn` and `hybridOut` audio buffers in `layer3.c` to prevent threads from overwriting each other's memory.
   - The decoder table initialization (`InitMP3`) was wrapped in an OpenMP critical section to prevent race conditions during concurrent startup.
   - The main decoding loop was updated to safely spin up fresh thread-safe MP3 decoder structs across all available CPU cores.

2. **Windows Unicode File Path Support (UTF-8 Bridge)**
   - The classic engine was hardcoded to use Windows' legacy ANSI text encoding, meaning it would completely fail to process files containing international characters (like Japanese) in their file paths.
   - Instead of completely rewriting the cross-platform codebase to use wide-strings (`wchar_t`), we built a custom "UTF-8 Bridge".
   - The application intercepts the raw Unicode command-line arguments natively (`GetCommandLineW()`) and translates them into UTF-8.
   - Custom I/O wrappers (`win_unicode.h`/`.c`) automatically intercept all internal calls to `fopen`, `remove`, `rename`, and `CreateFile`, translating the internal UTF-8 strings back into UTF-16 wide-strings to execute native Windows Unicode API calls (e.g. `_wfopen`).
   - Standard console output leverages `SetConsoleOutputCP(CP_UTF8)` so the terminal natively expects UTF-8 strings, enabling perfect rendering of Japanese characters (or falling back to clean square blocks instead of garbled text on older fonts).

## Building

This project includes a `compile.bat` script specifically tailored for **Microsoft Visual Studio (MSVC)**. It leverages the highest optimization flags (`/O2`) and explicitly enables OpenMP parallel processing (`/openmp`).

To build:
1. Open your "Developer Command Prompt for VS".
2. Run `compile.bat` in the root directory.
3. The newly built `mp3gain.exe` will be ready for use!
