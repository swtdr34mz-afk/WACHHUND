/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (WACHHUND) */
/* WACHHUND: three resonant filters side by side - a low pass, a band pass, a high pass - that prick up their ears when
 * something comes in: FOLLOW moves them with the level. BITE raises the resonance and lets it snap into a soft clipper. */
#include "FxCore.h"
using namespace fx;

enum { BITE, LOW, BAND, HIGH, RESO, FOLLOW, ATTACK, RELEASE, MIX };
const Spec &fxSpec()
{
    static const Spec s{
        "WACHHUND", "WACHHUND", "wachhund", "FILTER BANK", 0xffff4128u, 0, Lay::L2,
        {{"bite", "Bite", 0, 1, 0.4f}, {"low", "Low", 30, 1000, 180, Unit::Hz, 170}, {"band", "Band", 150, 6000, 900, Unit::Hz, 950}, {"high", "High", 800, 16000, 4500, Unit::Hz, 3600},
         {"reso", "Reso", 0, 1, 0.4f}, {"follow", "Follow", -1, 1, 0.3f}, {"attack", "Attack", 0.5f, 200, 5, Unit::Ms, 10}, {"release", "Release", 10, 2000, 150, Unit::Ms, 200}, {"mix", "Mix", 0, 1, 1}},
        BITE, "BITE", {LOW, BAND, HIGH, FOLLOW}, {LOW, BAND, HIGH, RESO, FOLLOW, ATTACK, RELEASE, MIX},
        {{"INIT", {}},
         {"GROWL", {{BITE, 0.7f}, {LOW, 90}, {BAND, 420}, {HIGH, 2600}, {RESO, 0.55f}, {FOLLOW, 0.6f}, {ATTACK, 12}, {RELEASE, 260}}},
         {"ON THE LEASH", {{BITE, 0.25f}, {LOW, 260}, {BAND, 1300}, {HIGH, 6500}, {RESO, 0.3f}, {FOLLOW, -0.25f}, {MIX, 0.7f}}},
         {"BEWARE OF THE DOG", {{BITE, 1}, {LOW, 120}, {BAND, 700}, {HIGH, 3000}, {RESO, 0.75f}, {FOLLOW, 0.9f}, {ATTACK, 2}, {RELEASE, 90}, {MIX, 0.85f}}}}};
    return s;
}
namespace
{
struct Svf { float s1 = 0, s2 = 0; void reset() { s1 = s2 = 0; } void operator()(float x, float g, float k, float &lp, float &bp, float &hp) { const float d = 1 / (1 + g * (g + k)); hp = (x - (g + k) * s1 - s2) * d; bp = g * hp + s1; s1 = g * hp + bp; lp = g * bp + s2; s2 = g * bp + lp; } };
struct Dog : Engine {
    double sr = 48000; Svf f[2][3]; Over4 os[2]; Delay dry[2]; Smooth sF[3], sFo, sB, sR, sMix; float env = 0, g[3] = {0.01f, 0.1f, 0.4f}, hz[3] = {}; int tick = 0;
    int latency() const override { return Over4::latency; }
    void prepare(double r, int) override { sr = r; for (auto &s : sF) s.prepare(sr, 30); for (auto *s : {&sFo, &sB, &sR, &sMix}) s->prepare(sr, 30); for (auto &d : dry) d.prepare(Over4::latency); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) { for (auto &q : f[c]) q.reset(); os[c].reset(); dry[c].reset(); } env = 0; tick = 0; for (auto &s : sF) s.first = true; for (auto *s : {&sFo, &sB, &sR, &sMix}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        const float kA = coef(p[ATTACK], sr), kR = coef(p[RELEASE], sr); float eMax = 0, pk = 0;
        for (int i = 0; i < n; i++) {
            const float a = std::max(std::fabs(L[i]), std::fabs(R[i])); env = a + (a > env ? kA : kR) * (env - a);
            const float e = clamp((lin2db(env) + 45) / 45, 0, 1), fo = sFo(p[FOLLOW]); eMax = std::max(eMax, e);
            const float bite = sB(p[BITE]), q = sR(p[RESO]), k = 1.9f * std::pow(0.030f, clamp(0.62f * q + 0.38f * bite, 0, 1)), mx = sMix(p[MIX]); float lf[3]; for (int j = 0; j < 3; j++) lf[j] = sF[j](std::log2(p[LOW + j]));
            if ((tick++ & 7) == 0) for (int j = 0; j < 3; j++) { hz[j] = clamp(std::exp2(lf[j] + fo * e * 3.2f), 20, (float)std::min(18000.0, sr * 0.42)); g[j] = std::tan(PI * hz[j] / (float)sr); }
            const float dr = 0.6f + 4.5f * bite * bite, calm = std::sqrt(k / 1.9f), out = (1.25f - 0.25f * bite) * (0.55f + 0.45f * calm) ; float *io[2] = {L, R};
            for (int c = 0; c < 2; c++) {
                float lp, bp, hp, o = 0; f[c][0](io[c][i], g[0], k, lp, bp, hp); o += lp; f[c][1](io[c][i], g[1], k, lp, bp, hp); o += bp * 1.1f; f[c][2](io[c][i], g[2], k, lp, bp, hp); o += hp;
                const float y = os[c](o, [&](float v) { return std::tanh(v * dr) / (0.6f + 0.55f * (dr - 0.6f)); }) * out * 0.95f, d = dry[c](io[c][i]);
                io[c][i] = d + mx * (y - d); pk = std::max(pk, std::fabs(io[c][i]));
            }
        }
        for (int j = 0; j < 3; j++) m[(size_t)j] = hz[j]; m[3] = eMax; m[4] = pk;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Dog>(); }
