#include "fxtest.h"
enum { BITE, LOW, BAND, HIGH, RESO, FOLLOW, ATTACK, RELEASE, MIX };
void pluginTests()
{
    auto v = values(); v[FOLLOW] = 0; v[RESO] = 0.7f; v[BITE] = 0;
    const auto g = [&](double f) { return rms(run(v, sine(48000, 1, f, -30), 48000).L, 24000) + 33.01; };
    std::printf("  170 Hz %+.1f, 400 Hz %+.1f, 900 Hz %+.1f, 2 kHz %+.1f, 4.5 kHz %+.1f dB\n", g(170), g(400), g(900), g(2000), g(4500)); CHECK(g(170) > g(400) + 5 && g(900) > g(400) + 5 && g(900) > g(2000) + 5 && g(4500) > g(2000) + 4, "no teeth");
    v[FOLLOW] = 1; auto e = fxMakeEngine(); e->prepare(48000, 256); run(v, sine(48000, 1, 300, -6), 48000, 256, e.get()); const float up = e->m[1]; run(v, sine(48000, 3, 300, -80), 48000, 256, e.get()); std::printf("  FOLLOW: BAND goes from %.0f to %.0f Hz\n", (double)e->m[1], (double)up); CHECK(up > 3 * e->m[1], "FOLLOW");
    v = values(); v[BITE] = 1; v[RESO] = 1; auto o = run(v, drums(48000, 4), 48000); float p = 0; for (float x : o.L) p = std::max(p, std::fabs(x)); std::printf("  everything up: peak %.2f\n", (double)p); CHECK(p < 1.8f, "the dog bites its owner");
    /* the report "take care that the screeching does not end in distortion": BITE and RESO all the way up, a tone on every tooth, loud and quiet */
    v[FOLLOW] = 0; double worst = -200, most = -200; for (double f : {60.0, 180.0, 420.0, 900.0, 2000.0, 4500.0}) for (double dB : {-3.0, -12.0, -30.0}) { auto in = sine(48000, 2, f, dB), q = run(v, in, 48000); const double b = toneDb(q.L, f, 48000, 48000); double h = -200; for (int k = 2; k < 8 && k * f < 23000; k++) h = std::max(h, toneDb(q.L, k * f, 48000, 48000) - b); worst = std::max(worst, h); float a = 0; for (size_t i = 24000; i < q.L.size(); i++) a = std::max(a, std::fabs(q.L[i])); most = std::max(most, 20 * std::log10((double)a) - dB); CHECK(h < -38, "%.0f Hz at %.0f dB: distortion (%.0f dB)", f, dB, h); }
    std::printf("  everything up: harmonics at most %.0f dB, level at most %+.1f dB\n", worst, most); CHECK(most < 3, "screams");
    /* and with FOLLOW: the filters follow the notes, not the waves of the bass */
    v[FOLLOW] = 1; v[ATTACK] = 0.5f; v[RELEASE] = 60; { auto q = run(v, sine(48000, 2, 70, -6), 48000); const double b = toneDb(q.L, 70, 48000, 48000); double h = -200; for (int k = 2; k < 8; k++) h = std::max(h, toneDb(q.L, 70.0 * k, 48000, 48000) - b); std::printf("  FOLLOW on a 70 Hz bass: harmonics %.0f dB\n", h); CHECK(h < -30, "FOLLOW distorts a bass (%.0f dB)", h); }
    for (int pr = 0; pr < 4; pr++) { auto in = pad(48000, 3), q = run(values(pr), in, 48000); float a = 0, b = 0; for (size_t i = 0; i < in.L.size(); i++) { a = std::max(a, std::fabs(in.L[i])); b = std::max(b, std::fabs(q.L[i])); } std::printf("  program %d on a pad: peak %+.1f dB, level %+.1f dB\n", pr, 20 * std::log10((double)(b / a)), rms(q.L, 48000) - rms(in.L, 48000)); CHECK(b < 1.5f * a, "program %d is far louder than the input", pr); }
}
