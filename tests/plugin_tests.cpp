#include "fxtest.h"
enum { BITE, LOW, BAND, HIGH, RESO, FOLLOW, ATTACK, RELEASE, MIX };
void pluginTests()
{
    auto v = values(); v[FOLLOW] = 0; v[RESO] = 0.7f; v[BITE] = 0;
    const auto g = [&](double f) { return rms(run(v, sine(48000, 1, f, -30), 48000).L, 24000) + 33.01; };
    std::printf("  170 Hz %+.1f, 400 Hz %+.1f, 900 Hz %+.1f, 2 kHz %+.1f, 4.5 kHz %+.1f dB\n", g(170), g(400), g(900), g(2000), g(4500)); CHECK(g(170) > g(400) + 5 && g(900) > g(400) + 5 && g(900) > g(2000) + 5 && g(4500) > g(2000) + 4, "no teeth");
    v[FOLLOW] = 1; auto e = fxMakeEngine(); e->prepare(48000, 256); run(v, sine(48000, 1, 300, -6), 48000, 256, e.get()); const float up = e->m[1]; run(v, sine(48000, 3, 300, -80), 48000, 256, e.get()); std::printf("  FOLLOW: BAND goes from %.0f to %.0f Hz\n", (double)e->m[1], (double)up); CHECK(up > 3 * e->m[1], "FOLLOW");
    v = values(); v[BITE] = 1; v[RESO] = 1; auto o = run(v, drums(48000, 4), 48000); float p = 0; for (float x : o.L) p = std::max(p, std::fabs(x)); std::printf("  everything up: peak %.2f\n", (double)p); CHECK(p < 1.8f, "the dog bites its owner");
}
