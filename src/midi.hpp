#pragma once

#include <cmath>

#define TUNING 440.0

inline float midiToFreqeuncy(int note) { return TUNING * pow(2.0, (note - 69.0) / 12.0); }

enum MidiEventType { NoteOn, NoteOff, ControlChange };

struct MidiEvent {
    MidiEventType type;

    // NoteOn or NoteOff
    int note = 0;
    int velocity = 0;

    // ControlChange
    int controller = 0;
    int value = 0;
};
