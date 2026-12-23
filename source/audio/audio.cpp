#include "audio.hpp"

#ifdef __3DS__
#include <3ds.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ekg3ds {
namespace audio {

namespace {

constexpr int   kRate        = 22050;
constexpr int   kTickLen     = 220;    // 10 ms
constexpr int   kConfLen     = 1100;   // 50 ms
constexpr int   kErrLen      = 2400;   // 110 ms
constexpr int   kBeepLen     = 1200;   // 54 ms ICU QRS pulse beep
constexpr int   kChargeLen   = 11025;  // 0.50 s rising capacitor whine
constexpr int   kShockLen    = 3300;   // 0.15 s crisp relay thump + discharge
constexpr int   kHeartLen    = 14000;  // 0.63 s S1 + systole + S2 + early diastole
constexpr float kTwoPi       = 6.28318530f;

enum Slot : int {
    kSlotTick = 0,
    kSlotConf = 1,
    kSlotErr  = 2,
    kSlotBeep = 3,
    kSlotChg  = 4,
    kSlotShk  = 5,
    kSlotH0   = 6, // Normal S1-S2
    kSlotH1   = 7, // Systolic diamond murmur (AS / HKMP)
    kSlotH2   = 8, // Holosystolic murmur (MR / TR)
    kSlotH3   = 9, // Early diastolic decrescendo (AR)
    kSlotH4   = 10,// Mid-diastolic rumble + OS (MS)
    kSlotCnt  = 11
};

bool        g_ready  = false;
bool        g_failed = false;
int16_t*    g_pcm[kSlotCnt]{};
ndspWaveBuf g_wbuf[kSlotCnt]{};

int16_t clamp_pcm(float s) {
    int v = static_cast<int>(s * 32767.0f);
    if (v >  32767) v =  32767;
    if (v < -32767) v = -32767;
    return static_cast<int16_t>(v);
}

float hash_noise(uint32_t n) {
    n = (n << 13) ^ n;
    uint32_t m = (n * (n * n * 15731u + 789221u) + 1376312589u) & 0x7fffffffu;
    return 1.0f - static_cast<float>(m) / 1073741824.0f;
}

void build_heart_slot(int16_t* dst, int len, int kind) {
    // Low-pass filtered noise state for realistic whooshing murmur timbre
    float lp1 = 0.0f, lp2 = 0.0f;
    for (int i = 0; i < len; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float s = 0.0f;
        // S1 ("LUB") at 0.02s
        if (sec >= 0.015f && sec < 0.11f) {
            float dt = sec - 0.015f;
            s += std::sin(kTwoPi * (78.0f - 22.0f * dt) * dt) * std::exp(-34.0f * dt) * 0.55f;
        }
        // S2 ("DUB") at 0.30s
        if (sec >= 0.295f && sec < 0.38f) {
            float dt = sec - 0.295f;
            s += std::sin(kTwoPi * (112.0f - 28.0f * dt) * dt) * std::exp(-44.0f * dt) * 0.48f;
        }
        // Opening Snap for MS (kind == 4) at 0.37s
        if (kind == 4 && sec >= 0.365f && sec < 0.395f) {
            float dt = sec - 0.365f;
            s += std::sin(kTwoPi * 340.0f * dt) * std::exp(-120.0f * dt) * 0.28f;
        }
        // Filtered band noise for murmur envelope
        float wn = hash_noise(static_cast<uint32_t>(i * 17 + kind * 997));
        lp1 = lp1 * 0.78f + wn * 0.22f;
        lp2 = lp2 * 0.90f + lp1 * 0.10f;
        float band = (kind == 4) ? lp2 : (lp1 - lp2 * 0.55f);

        float env = 0.0f;
        if (kind == 1 && sec >= 0.06f && sec < 0.28f) {
            // Crescendo-decrescendo systolic diamond
            float u = (sec - 0.06f) / 0.22f;
            env = std::sin(3.14159265f * u) * 0.52f;
        } else if (kind == 2 && sec >= 0.03f && sec < 0.30f) {
            // Holosystolic uniform band
            env = 0.42f;
        } else if (kind == 3 && sec >= 0.31f && sec < 0.58f) {
            // Early diastolic decrescendo blow
            float u = (sec - 0.31f) / 0.27f;
            env = std::exp(-3.4f * u) * 0.48f;
        } else if (kind == 4 && sec >= 0.38f && sec < 0.61f) {
            // Low-pitched mid-diastolic rumble
            float u = (sec - 0.38f) / 0.23f;
            env = std::sin(3.14159265f * u) * 0.65f;
        }
        s += band * env;
        dst[i] = clamp_pcm(s * 0.72f);
    }
}

bool ensure_init() {
    if (g_ready)  return true;
    if (g_failed) return false;
    if (R_FAILED(ndspInit())) { g_failed = true; return false; }

    const int lens[kSlotCnt] = {
        kTickLen, kConfLen, kErrLen, kBeepLen, kChargeLen, kShockLen,
        kHeartLen, kHeartLen, kHeartLen, kHeartLen, kHeartLen
    };
    for (int s = 0; s < kSlotCnt; ++s) {
        g_pcm[s] = static_cast<int16_t*>(linearAlloc(static_cast<size_t>(lens[s]) * sizeof(int16_t)));
        if (!g_pcm[s]) {
            for (int k = 0; k < s; ++k) { linearFree(g_pcm[k]); g_pcm[k] = nullptr; }
            ndspExit();
            g_failed = true;
            return false;
        }
    }

    for (int i = 0; i < kTickLen; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(kTickLen);
        float env = std::exp(-7.5f * t) * 0.5f * (1.0f - std::cos(kTwoPi * t));
        float ph  = kTwoPi * (500.0f - 160.0f * t) * (static_cast<float>(i) / static_cast<float>(kRate));
        g_pcm[kSlotTick][i] = clamp_pcm(std::sin(ph) * env * 0.16f);
    }
    for (int i = 0; i < kConfLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float t   = static_cast<float>(i) / static_cast<float>(kConfLen);
        float f   = (t < 0.45f) ? 660.0f : 990.0f;
        float env = (t < 0.45f) ? std::exp(-7.0f * t) : std::exp(-6.5f * (t - 0.45f));
        g_pcm[kSlotConf][i] = clamp_pcm(std::sin(kTwoPi * f * sec) * env * 0.22f);
    }
    for (int i = 0; i < kErrLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float t   = static_cast<float>(i) / static_cast<float>(kErrLen);
        float env = std::exp(-4.5f * t) * std::sin(3.14159265f * t);
        g_pcm[kSlotErr][i] = clamp_pcm((std::sin(kTwoPi * 240.0f * sec) * 0.18f + std::sin(kTwoPi * 185.0f * sec) * 0.10f) * env);
    }
    for (int i = 0; i < kBeepLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float ramp = 1.0f;
        if (i < 80) ramp = static_cast<float>(i) / 80.0f;
        else if (i > kBeepLen - 160) ramp = static_cast<float>(kBeepLen - i) / 160.0f;
        g_pcm[kSlotBeep][i] = clamp_pcm(std::sin(kTwoPi * 880.0f * sec) * ramp * 0.13f);
    }
    // Defibrillator rising capacitor charge whine (400 Hz -> 2200 Hz)
    float ph_c = 0.0f;
    for (int i = 0; i < kChargeLen; ++i) {
        float u = static_cast<float>(i) / static_cast<float>(kChargeLen);
        float f = 420.0f + 1850.0f * u * u;
        ph_c += kTwoPi * f / static_cast<float>(kRate);
        float env = std::min(1.0f, u * 12.0f) * (1.0f - 0.2f * u);
        g_pcm[kSlotChg][i] = clamp_pcm(std::sin(ph_c) * env * 0.18f);
    }
    // Defibrillator crisp discharge thump + click
    for (int i = 0; i < kShockLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float thump = std::sin(kTwoPi * (140.0f - 80.0f * sec) * sec) * std::exp(-24.0f * sec);
        float snap  = hash_noise(static_cast<uint32_t>(i * 31)) * std::exp(-75.0f * sec) * 0.55f;
        g_pcm[kSlotShk][i] = clamp_pcm((thump * 0.45f + snap) * 0.65f);
    }

    for (int m = 0; m < 5; ++m) build_heart_slot(g_pcm[kSlotH0 + m], kHeartLen, m);

    for (int s = 0; s < kSlotCnt; ++s) {
        DSP_FlushDataCache(g_pcm[s], static_cast<u32>(lens[s] * sizeof(int16_t)));
        std::memset(&g_wbuf[s], 0, sizeof(g_wbuf[s]));
        g_wbuf[s].data_vaddr = g_pcm[s];
        g_wbuf[s].nsamples   = static_cast<u32>(lens[s]);
    }

    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    for (int ch = 0; ch < 3; ++ch) {
        ndspChnReset(ch);
        ndspChnSetInterp(ch, NDSP_INTERP_LINEAR);
        ndspChnSetRate(ch, static_cast<float>(kRate));
        ndspChnSetFormat(ch, NDSP_FORMAT_MONO_PCM16);
        float mix[12] = {0.45f, 0.45f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        ndspChnSetMix(ch, mix);
    }

    g_ready = true;
    return true;
}

void trigger(int ch, int slot, bool enabled, float gain = 0.45f) {
    if (!enabled) return;
    if (!ensure_init() || !g_pcm[slot]) return;
    float g = std::clamp(gain, 0.08f, 0.90f);
    float mix[12] = {g, g, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    ndspChnSetMix(ch, mix);
    ndspChnWaveBufClear(ch);
    g_wbuf[slot].status = NDSP_WBUF_FREE;
    ndspChnWaveBufAdd(ch, &g_wbuf[slot]);
}

} // namespace

void init() {}

void exit() {
    if (!g_ready) return;
    for (int ch = 0; ch < 3; ++ch) ndspChnWaveBufClear(ch);
    for (int s = 0; s < kSlotCnt; ++s) {
        if (g_pcm[s]) { linearFree(g_pcm[s]); g_pcm[s] = nullptr; }
    }
    ndspExit();
    g_ready = false;
}

void play_tick(bool enabled)         { trigger(0, kSlotTick, enabled, 0.42f); }
void play_confirm(bool enabled)      { trigger(0, kSlotConf, enabled, 0.45f); }
void play_error(bool enabled)        { trigger(0, kSlotErr,  enabled, 0.45f); }
void play_qrs_beep(bool enabled)     { trigger(1, kSlotBeep, enabled, 0.40f); }
void play_defib_charge(bool enabled) { trigger(2, kSlotChg,  enabled, 0.48f); }
void play_defib_shock(bool enabled)  { trigger(2, kSlotShk,  enabled, 0.55f); }

void play_heart_cycle(bool enabled, int murmur_kind, float proximity_01) {
    int k = std::clamp(murmur_kind, 0, 4);
    float vol = 0.20f + 0.65f * std::clamp(proximity_01, 0.0f, 1.0f);
    trigger(2, kSlotH0 + k, enabled, vol);
}

} // namespace audio
} // namespace ekg3ds
#else
namespace ekg3ds {
namespace audio {
void init() {}
void exit() {}
void play_tick(bool) {}
void play_confirm(bool) {}
void play_error(bool) {}
void play_qrs_beep(bool) {}
void play_defib_charge(bool) {}
void play_defib_shock(bool) {}
void play_heart_cycle(bool, int, float) {}
} // namespace audio
} // namespace ekg3ds
#endif
