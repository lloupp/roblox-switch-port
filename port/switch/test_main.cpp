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
    printf("video: %s\n", video.init() ? "OK framebuffer" : "FAIL");
    video.clear(RGBA8_MAXALPHA(0, 0, 255)); // blue = backend alive

    cordial_switch::AudioBackend audio;
    printf("audio: %s\n", audio.open(48000, 2) ? "OK audout" : "FAIL");
    printf("write_silence: %s\n", audio.write_silence() ? "OK" : "FAIL");
    // Keep process alive ~3 s so the console (screenshot) shows the prints.
    for (int i = 0; i < 30; ++i) { svcSleepThread(100000000ULL); }

    cordial_switch::InputBackend input;
    printf("input: %s\n", input.init() ? "OK pad" : "FAIL");

    long long sz = 0;
    printf("libroblox.so: %s (%lld bytes)\n",
           cordial_switch::libroblox_present("sdmc:/roblox/libroblox.so", &sz) ? "OK" : "MISSING", sz);

    audio.close(); video.exit();
    printf("=== clean exit ===\n");
    return 0;
}
