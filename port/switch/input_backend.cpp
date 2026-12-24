// Port: Cordial input -> libnx pad. Polls Joy-Con/handheld, reports edges.
// Replaces the Wayland/X11 keyboard+pointer path for the Switch build.
#include <switch.h>

namespace cordial_switch {

class InputBackend {
    PadState pad_{};
public:
    bool init() {
        padConfigureInput(1, HidNpadStyleTag_NpadFullKey | HidNpadStyleTag_NpadHandheld);
        padInitializeDefault(&pad_);
        return true;
    }
    // Returns pressed-this-frame buttons (edge), 0 if none.
    u64 poll_edge() {
        padUpdate(&pad_);
        static u64 prev = 0;
        u64 now = padGetButtons(&pad_);
        u64 edge = now & ~prev; prev = now;
        return edge;
    }
    bool has_touch() { return false; } // INFERRED: touch needs nwindow; stub until video port
};

} // namespace cordial_switch
