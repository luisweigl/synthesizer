#pragma once

#include "SPSCQueue.h"
#include "filter.hpp"
#include "lfo.hpp"
#include "midi.hpp"
#include "oscillator.hpp"
#include "voice.hpp"

#define VOICES 8
#define OSCILLATORS 2
#define QUEUE 128

class Synthesizer {

  private:
    rigtorp::SPSCQueue<MidiEvent> midiQueue;
    std::array<Voice, VOICES> voices;
    std::array<Oscillator, OSCILLATORS> oscillators;
    Envelope envelope;
    Filter filter;
    LFO lfo;
    float level;

  public:
    Synthesizer(float sampleRate);

    void noteOn(int note, int velocity);
    void noteOff(int note);

    float getSample();
};