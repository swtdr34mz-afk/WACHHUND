/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (WACHHUND) */
/* A dog in the dark. Its eyes open with the level and follow the sound; the teeth are the filters, longer where they are tuned to. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float env = 0, f[3] = {120, 900, 4000}, bite = 0, blink = 1, next = 3, t = 0, shown = -1; juce::Random r{7}; int still = 0;
    bool advance(const fx::View &v) override
    {
        const float w = v.meter(3); env += (w - env) * (w > env ? 0.5f : 0.10f); for (int i = 0; i < 3; i++) { const float q = v.meter(i) > 1 ? v.meter(i) : v.value(1 + i); f[i] *= std::pow(q / f[i], 0.4f); } bite += (v.value(0) - bite) * 0.3f;
        t += v.dt; if (t > next) { next = t + 2.5f + 4 * r.nextFloat(); blink = 0; } blink = juce::jmin(1.0f, blink + v.dt * 6);
        const float s = env * 50 + std::log2(f[0] * f[1]) * 3 + std::log2(f[2]) * 4 + bite * 20 + blink * 3; still = std::abs(s - shown) < 0.02f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        layer([this](fx::Canvas &c) { juce::ColourGradient g(c.a.withMultipliedBrightness(0.10f + 0.20f * env), c.A / 2, 36, Colour(0xff050202), c.A * 0.92f, 36, true); c.g.setGradientFill(g); c.g.fillAll(); }, 0);
        layer([](fx::Canvas &c) { const float x = c.A / 2; juce::Path p; p.startNewSubPath(x - 36, 60); p.lineTo(x - 42, -2); p.lineTo(x - 22, 17); p.cubicTo(x - 10, 11, x + 10, 11, x + 22, 17); p.lineTo(x + 42, -2); p.lineTo(x + 36, 60); p.lineTo(x + 22, 101); p.lineTo(x - 22, 101); p.closeSubPath(); c.fill(p, Colour(0xff030202)); c.stroke(p, 0.5f, c.a.withAlpha(0.35f)); }, 0.35f);
        const float open = juce::jlimit(0.05f, 1.0f, (0.28f + 0.72f * env) * (blink < 0.5f ? 1 - 2 * blink : 2 * blink - 1));
        layer([&](fx::Canvas &c) { for (float s : {-1.0f, 1.0f}) { const float x = c.A / 2 + s * 17, m = 36; const auto y = [&](float v) { return m + (v - m) * open; }; juce::Path p; p.startNewSubPath(x - s * 8, y(41)); p.cubicTo(x - s * 2, y(32), x + s * 5, y(30), x + s * 9, y(29)); p.cubicTo(x + s * 7, y(38), x, y(42), x - s * 8, y(41)); p.closeSubPath(); c.fill(p, c.a.interpolatedWith(juce::Colours::white, 0.25f + 0.35f * env)); } }, 0.7f + 1.3f * env);
        layer([&](fx::Canvas &c) { const float look = juce::jlimit(-2.5f, 2.5f, std::log2(f[1] / 900) * 1.2f); for (float s : {-1.0f, 1.0f}) { const float x = c.A / 2 + s * 17.5f + look, h = 4 * open; c.g.setColour(Colour(0xff190000)); c.g.fillEllipse(x - 1.3f, 35.5f - h, 2.6f, 2 * h); } }, 0);
        const auto teeth = [this](fx::Canvas &c, bool up) {
            juce::Path p; const int n = 21; const float w = (c.A - 12) / (float)n;
            for (int i = 0; i < n; i++) { const float hz = 40 * std::pow(350.0f, ((float)i + 0.5f) / (float)n); float g = 0; for (float q : f) { const float o = std::log2(hz / q); g += std::exp(-o * o * (1.2f + 3 * bite)); }
                const float h = (up ? 5.0f : 4.0f) + (up ? 17.0f : 12.0f) * juce::jmin(1.1f, g) * (0.55f + 0.45f * bite) + 2.5f * std::abs(std::sin((float)i * 1.35f + (up ? 0.6f : 2.0f))), x = 6 + w * (float)i, y = up ? 57.0f - 3 * env : 92.0f + 1.5f * env, d = up ? 1.0f : -1.0f;
                if (i == 0) p.startNewSubPath(x, y); else p.lineTo(x, y); p.lineTo(x + w * 0.44f, y + d * h); p.lineTo(x + w * 0.56f, y + d * h * 0.96f); p.lineTo(x + w, y); }
            return p; };
        layer([&](fx::Canvas &c) { c.stroke(teeth(c, true), 1.1f, c.hi); }, 1.0f);
        layer([&](fx::Canvas &c) { c.stroke(teeth(c, false), 0.8f, c.a.withAlpha(0.85f)); }, 0.6f);
        layer([this](fx::Canvas &c) { const auto hz = [](float v) { return v >= 1000 ? juce::String(v / 1000, 1) + "k" : juce::String(juce::roundToInt(v)); }; c.text("LOW  " + hz(f[0]), 7, 12, 7.0f, c.a); c.text("BAND  " + hz(f[1]), 7, 21.5f, 7.0f, c.a); c.text("HIGH  " + hz(f[2]), c.A - 17, 12, 7.0f, c.a, 1); c.text("ENV  " + juce::String(juce::roundToInt(env * 100)), c.A - 7, 21.5f, 7.0f, c.a, 1); }, 0.45f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
