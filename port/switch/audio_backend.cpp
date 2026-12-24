// Port: Cordial native/ -> libnx audio (replaces alsa_backend.cpp / pipewire_backend.cpp)
// Host backend: audout (IAudioOut), 48 kHz stereo S16. Silence = PCM zero.
// Recycle loop: append -> GetReleased -> append (no audoutPlayBuffer: it blocks).
#include <switch.h>
#include <cstdio>
#include <cstring>
#include <vector>

namespace cordial_switch {

class AudioBackend {
    AudioOutBuffer buf_{};
    std::vector<s16> pcm_{};
    bool open_ = false;
public:
    bool open(u32 sample_rate, u32 channels) {
        if (R_FAILED(audoutInitialize())) return false;
        // List real devices first: "AudioOut" is not a device name.
        char names[16 * 256]{}; u32 count = 0;
        if (R_FAILED(audoutListAudioOuts(names, 16, &count)) || count == 0)
            return false;
        // Copy immediately: names lives in the service buffer, freed on exit.
        char dev_buf[64]{}; std::strncpy(dev_buf, names, sizeof(dev_buf) - 1);
        printf("audout: devices=%u first='%s'\n", count, dev_buf);
        const char* dev = dev_buf; char out[256]{};
        u32 rate = 48000, ch = 2; PcmFormat fmt{}; AudioOutState st{};
        if (R_FAILED(audoutOpenAudioOut(dev, out, sample_rate, channels, &rate, &ch, &fmt, &st)))
            return false;
        printf("audout: open rate=%u ch=%u fmt=%d st=%d out='%s'\n", rate, ch, (int)fmt, (int)st, out);
        pcm_.assign(49152, 0); // 98304 B = 24 * 0x1000 (audout requires 0x1000-aligned)
        buf_.buffer = pcm_.data(); buf_.buffer_size = pcm_.size() * sizeof(s16);
        buf_.data_size = buf_.buffer_size; buf_.data_offset = 0;
        open_ = true;
        return R_SUCCEEDED(audoutStartAudioOut());
    }
    bool write_silence() { // queue one buffer; caller re-queues on release
        if (!open_) return false;
        return R_SUCCEEDED(audoutAppendAudioOutBuffer(&buf_));
    }
    // Recycle loop: append -> GetReleased -> append (no audoutPlayBuffer: it blocks).
    bool recycle(u32 iterations) {
        if (!open_) return false;
        // One buffer is already queued by write_silence(); recycle it:
        // GetReleased (blocks until played) -> append again. Never append twice.
        for (u32 i = 0; i < iterations; ++i) {
            AudioOutBuffer* released = nullptr;
            u32 count = 0;
            if (R_FAILED(audoutGetReleasedAudioOutBuffer(&released, &count))) return false;
            printf("recycle[%u]: released=%p count=%u\n", i, (void*)released, count);
            if (R_FAILED(audoutAppendAudioOutBuffer(&buf_))) return false;
        }
        return true;
    }
    void close() { if (open_) { audoutStopAudioOut(); audoutExit(); open_ = false; } }
};

} // namespace cordial_switch