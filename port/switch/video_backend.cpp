// Port: Cordial display -> libnx framebuffer (software). Clears to a solid
// colour; GLES3/NVK presentation is the next gate (libnx has no EGL headers here).
#include <switch.h>

namespace cordial_switch {

class VideoBackend {
    Framebuffer fb_{};
    bool init_ = false;
public:
    bool init() {
        fb_.win = nwindowGetDefault();
        if (!fb_.win) return false;
        if (R_FAILED(framebufferCreate(&fb_, fb_.win, 1280, 720, PIXEL_FORMAT_RGBA_8888, 2)))
            return false;
        if (R_FAILED(framebufferMakeLinear(&fb_))) return false;
        init_ = true;
        return true;
    }
    void clear(u32 rgba) {
        if (!init_) return;
        u32* p = (u32*)framebufferBegin(&fb_, nullptr);
        if (!p) p = (u32*)fb_.buf_linear; // fallback: linear buffer
        if (!p) return;
        for (u32 i = 0; i < fb_.width_aligned * fb_.height_aligned; ++i) p[i] = rgba;
        framebufferEnd(&fb_);
    }
    void exit() { if (init_) { framebufferClose(&fb_); init_ = false; } }
};

} // namespace cordial_switch
