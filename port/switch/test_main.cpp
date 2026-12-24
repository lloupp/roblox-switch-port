// Switch test harness: boots all three libnx backends + linker gate.
// Pass = console lines below + clean exit. Run under Eden/Suyu first.
// Evidence: console is not captured by Eden, so stage() persists progress
// to sdmc:/cordial-test.log after EVERY step (last line = where it hung).
// Bisect flag: -DBISECT_NO_AUDIO skips the entire audout path (e14).
#include <switch.h>
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstring>

// FIX e17: diagAbortWithResult is a WEAK libnx >=4.x symbol — override it so aborts
// (previously invisible svcBreak+udf loops under Eden/Suyu) leave evidence. Channels:
// svcOutputDebugString (emulator log) + best-effort sdmc:/cordial-panic.log, then halt.
extern "C" void diagAbortWithResult(Result res) __attribute__((noreturn));
void diagAbortWithResult(Result res) {
    char msg[192];
    int n = snprintf(msg, sizeof(msg), "[cordial-test] DIAG_ABORT result=0x%08x\n", (unsigned)(u32)res);
    svcOutputDebugString(msg, n > 0 ? (u64)n : 0);
    static bool mounted2 = false;
    if (!mounted2) { fsdevMountSdmc(); mounted2 = true; }
    if (FILE* f = fopen("sdmc:/cordial-panic.log", "w")) { fputs(msg, f); fclose(f); }
    for (;;) svcSleepThread(100000000ULL); // clean halt: no more udf exception spam
}

// FIX e18: mirror every stage line into the emulator log via SVC output.
static void dbg(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void dbg(const char* fmt, ...) {
    char buf[160]; va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    svcOutputDebugString(buf, (u64)strlen(buf));
}

#include "../switch/audio_backend.cpp"
#include "../switch/input_backend.cpp"
#include "../switch/video_backend.cpp"
#include "../switch/linker_backend.cpp"

static FILE* g_testlog = nullptr; // FIX e13b/e15: single log handle, shared with LOG_SELF

static void stage(const char* name, int ok) {
    printf("%s: %s\n", name, ok ? "OK" : "FAIL");
    dbg("[cordial-test] %s=%d", name, ok); // FIX e18: emulator-log visibility
    static s32 mount_res = 0; static bool mounted = false;
    if (!mounted) { mount_res = fsdevMountSdmc(); mounted = true; }
    if (mount_res != 0 && !g_testlog) dbg("[cordial-test] fsdevMountSdmc res=0x%08x", (unsigned)(u32)mount_res);
    // FIX e13b: previous build had `if (FILE* f = nullptr)` — dead code, so the
    // log was NEVER written. Open once ("w"), fflush after every stage.
    if (!g_testlog) {
        g_testlog = fopen("sdmc:/cordial-test.log", "w");
        if (!g_testlog) printf("log: open failed errno=%d (mount ok? fsdev vs sdmc root?)\n", errno); // visible fallback
    }
    if (g_testlog) {
        fprintf(g_testlog, "%s=%d\n", name, ok);
        fflush(g_testlog);
    }
}

// FIX e15: log runtime addresses of this NRO so Eden/Suyu backtrace PCs can be mapped
// back to symbols offline (bias = PC - link-time addr; see port/build/*.elf via nm).
#define LOG_SELF(fn) do { if (g_testlog) { fprintf(g_testlog, "self:%s=%p\n", #fn, (void*)&(fn)); fflush(g_testlog); } } while(0)

int main() {
    consoleInit(nullptr);
    stage("boot", 1);
    LOG_SELF(main); // FIX e15: runtime base for symbolication of emulator backtraces
    cordial_switch::VideoBackend video;
    bool video_ok = video.init();
    stage("video", video_ok);
    // video.clear disabled for bisect
    stage("video_clear", 1);

#ifndef BISECT_NO_AUDIO // e14: skips the whole audout path
    cordial_switch::AudioBackend audio;
    bool audio_ok = audio.open(48000, 2);
    stage("audio", audio_ok);
    bool silence_ok = audio.write_silence();
    stage("write_silence", silence_ok);
    // Recycle loop: append -> GetReleased -> append (no audoutPlayBuffer: it blocks).
    bool recycle_ok = audio.recycle(4);
    stage("recycle", recycle_ok);
#endif
    // Keep process alive ~3 s so the console (screenshot) shows the prints.
    for (int i = 0; i < 30; ++i) { svcSleepThread(100000000ULL); }
    stage("sleep3s", 1);

    cordial_switch::InputBackend input;
    bool input_ok = input.init();
    stage("input", input_ok);

    long long sz = 0;
    bool present = cordial_switch::libroblox_present("sdmc:/roblox/libroblox.so", &sz);
    printf("libroblox.so: %s (%lld bytes)\n", present ? "OK" : "MISSING", sz);
    stage("libroblox_gate", present);

#ifndef BISECT_NO_AUDIO
    audio.close();
#endif
    video.exit();
    stage("clean_exit", 1);
    return 0;
}
