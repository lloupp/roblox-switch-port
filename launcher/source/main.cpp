// Roblox Switch Port launcher — libnx
// Detects: sdmc:/roblox/libroblox.so (arm64-v8a) + base.apk + place (.rbxl/.rbxm)
// Backends (see docs/ROADMAP.md): 1) Cordial aarch64  2) Bloxicon 2016  3) Android
#include <switch.h>
#include <cstdio>
#include <cstring>
#include <sys/stat.h>

static bool file_exists(const char* p, long long* size_out = nullptr) {
    struct stat st;
    if (stat(p, &st) != 0) return false;
    if (size_out) *size_out = (long long)st.st_size;
    return true;
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    consoleInit(nullptr);
    padConfigureInput(1, HidNpadStyleTag_NpadFullKey | HidNpadStyleTag_NpadHandheld);
    PadState pad; padInitializeDefault(&pad);

    bool lib = file_exists("sdmc:/roblox/libroblox.so");
    long long sz = 0; file_exists("sdmc:/roblox/libroblox.so", &sz);
    long long apk_sz = 0; file_exists("sdmc:/roblox/base.apk", &apk_sz);
    bool apk = apk_sz > 0;
    bool place = file_exists("sdmc:/roblox/place.rbxl") || file_exists("sdmc:/roblox/place.rbxm");

    printf("=== Roblox Switch Port ===\n");
    printf("libroblox.so : %s (%lld bytes)\n", lib ? "OK" : "MISSING", sz);
    printf("base.apk     : %s (%lld bytes)\n", apk ? "OK" : "MISSING", apk_sz);
    printf("place.rbxl   : %s\n", place ? "OK" : "MISSING");
    printf("\nBackends:\n");
    printf(" [1] Cordial aarch64 — libroblox.so via bionic linker\n");
    printf(" [2] Bloxicon 2016   — fonte 2016, servidor proprio\n");
    printf(" [3] Android         — Switchroot APK (driver fragil)\n");
    printf("\nA/START: launch best backend\nB: quit\n");

    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtons(&pad) & (HidNpadButton_Plus | HidNpadButton_A)) {
            // Backend real (verificado 2026-12-23 sob qemu-aarch64):
            //   qemu-aarch64 -L /usr/aarch64-linux-gnu \
            //     -E LD_LIBRARY_PATH=cordial-root/usr/lib:/usr/lib/aarch64-linux-gnu \
            //     cordial-root/usr/bin/cordial-run --lib-dir <arm64-v8a> \
            //     --apk sdmc:/roblox/base.apk --host-libc --game-activity
            //   -> LOADED 100.5 MB, "app ready: Landing" (login). No Switch,
            //   cordial-run ainda precisa de port libnx (bionic/GTK -> libnx).
            printf("\n>>> Backend %d: cordial-run --host-libc --game-activity\n"
                   "    (LOADED 100.5 MB / Landing verificado sob qemu; libnx port pendente)\n",
                   lib ? 1 : (place ? 2 : 3));
            break;
        }
        if (padGetButtons(&pad) & HidNpadButton_B) break;
    }
    return 0;
}
