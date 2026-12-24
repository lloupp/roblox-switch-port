// Minimal crash-isolation probes for Eden/Suyu (not part of the harness).
// Build three variants with -DPROBE_CONSOLE / -DPROBE_MOUNT to bisect what kills the NRO.
#include <switch.h>
#ifdef PROBE_MOUNT
#include <cstdio>
#endif

int main() {
#ifdef PROBE_CONSOLE
    consoleInit(nullptr);
#endif
#ifdef PROBE_MOUNT
    fsdevMountSdmc();
    if (FILE* f = fopen("sdmc:/cordial-probe.log", "w")) { fputs("probe-ok\n", f); fclose(f); }
#endif
    for (;;) svcSleepThread(100000000ULL);
    return 0;
}