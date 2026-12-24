// Switch test harness: boots all three libnx backends + linker gate.
// Pass = console lines below + clean exit. Run under Eden/Suyu first.
#include <switch.h>
#include <cstdio>
#include "../switch/audio_backend.cpp"
#include "../switch/input_backend.cpp"
#include "../switch/video_backend.cpp"
#include "../switch/linker_backend.cpp"

int main() {
    consoleInit(nullptr);
    printf("=== Cordial Switch port (libnx backends) ===\n");
    cordial_switch::VideoBackend video;
    bool video_ok = video.init();
    printf("video: %s\n", video_ok ? "OK framebuffer" : "FAIL");
    video.clear(RGBA8_MAXALPHA(0, 0, 255)); // blue = backend alive

    cordial_switch::AudioBackend audio;
    bool audio_ok = audio.open(48000, 2);
    printf("audio: %s\n", audio_ok ? "OK audout" : "FAIL");
    bool silence_ok = audio.write_silence();
    printf("write_silence: %s\n", silence_ok ? "OK" : "FAIL");
    // Recycle loop: append -> GetReleased -> append (no audoutPlayBuffer: it blocks).
    bool recycle_ok = audio.recycle(4);
    printf("recycle: %s\n", recycle_ok ? "OK" : "FAIL");
    // Keep process alive ~3 s so the console (screenshot) shows the prints.
    for (int i = 0; i < 30; ++i) { svcSleepThread(100000000ULL); }

    cordial_switch::InputBackend input;
    printf("input: %s\n", input.init() ? "OK pad" : "FAIL");

    long long sz = 0;
    printf("libroblox.so: %s (%lld bytes)\n",
           cordial_switch::libroblox_present("sdmc:/roblox/libroblox.so", &sz) ? "OK" : "MISSING", sz);

    audio.close(); video.exit();
    printf("=== clean exit ===\n");
    // Evidence: console is not captured by Eden, so persist results to sdmc.
    if (FILE* f = fopen("sdmc:/cordial-test.log", "w")) {
        fprintf(f, "video=%d audio=%d silence=%d recycle=%d\n", video_ok, audio_ok, silence_ok, recycle_ok);
        fclose(f);
    }
    return 0;
}