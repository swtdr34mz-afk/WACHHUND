/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "BITE", u8"From sniffing to snapping. It may howl, it never breaks up." },
    { "LOW", u8"The frequency of the low filter." },
    { "BAND", u8"The frequency of the middle filter." },
    { "HIGH", u8"The frequency of the high filter." },
    { "RESO", u8"How sharp the three peaks are." },
    { "FOLLOW", u8"The filters move with the level: right up, left down." },
    { "ATTACK", u8"How fast it pricks up its ears." },
    { "RELEASE", u8"How slowly it calms down." },
    { "MIX", u8"Dry to wet." },
    { "DISPLAY", u8"The eyes open with the level. The teeth are longest where the filters are." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"Three resonant filters side by side that follow what you play.", u8"" },
    { 'H', u8"Let him off the leash", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a synth, a guitar or drums (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Move LOW, BAND and HIGH until it talks." },
    { 'R', u8"STEP 3", u8"FOLLOW makes it react, BITE makes it bite." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
