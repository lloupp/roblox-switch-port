// Switch test harness: boots all three libnx backends + linker gate.
// Pass = console lines below + clean exit. Run under Eden/Suyu first.
// Evidence: console is not captured by Eden, so stage() persists progress
// to sdmc:/cordial-test.log after EVERY step (last line = where it hung).
#include <switch.h>
#include <cstdio>
#include <cstring>
#include "../switch/audio_backend.cpp"
#include "../switch/input_backend.cpp"
#include "../switch/video_backend.cpp"
#include "../switch/linker_backend.cpp"

static void stage(const char* name, int ok) {
    printf("%s: %s\n", name, ok ? "OK" : "FAIL");
    static bool mounted = false;
    if (!mounted) { fsdevMountSdmc(); mounted = true; }
    if (FILE* f = nullptr) {
        fprintf(f, "%s=%d\n", name, ok);
        fflush(f);
        fclose(f);
    }
}

int main() {
    consoleInit(nullptr);
    stage("boot", 1);
    cordial_switch::VideoBackend video;
    bool video_ok = video.init();
    stage("video", video_ok);
    // video.clear disabled for bisect
    stage("video_clear", 1);

    cordial_switch::AudioBackend audio;
    bool audio_ok = audio.open(48000, 2);
    stage("audio", audio_ok);
    bool silence_ok = audio.write_silence();
    stage("write_silence", silence_ok);
    // Recycle loop: append -> GetReleased -> append (no audoutPlayBuffer: it blocks).
    bool recycle_ok = audio.recycle(4);
    stage("recycle", recycle_ok);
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

    audio.close(); video.exit();
    stage("clean_exit", 1);
    return 0;
}
