#pragma once

#include "SPSCQueue.h"
#include "filter.hpp"
#include "lfo.hpp"
#include "midi.hpp"
#include "oscillator.hpp"
#include "voice.hpp"
#include <array>

#define VOICES 8
#define OSCILLATORS 2
#define QUEUE 128

enum OscillatorId { OSC1 = 0, OSC2 = 1 };

class Synthesizer {

  private:
    rigtorp::SPSCQueue<MidiEvent> midiQueue;
    std::array<Voice, VOICES> voices;
    std::array<Oscillator, OSCILLATORS> oscillators;
    std::array<float, OSCILLATORS> baseDetune{};
    Envelope envelope;
    Filter filter;
    LFO lfo;
    float level;

  public:
    Synthesizer(float sampleRate);

    void noteOn(int note, int velocity);
    void noteOff(int note);

    float getSample();

    // Oscillator
    void setWaveform(OscillatorId osc, Waveform waveform);
    void setOctave(OscillatorId osc, int octave);
    void setDetune(OscillatorId osc, float cents);
    void setPulseWidth(OscillatorId osc, float width);
    void setOscillatorLevel(OscillatorId osc, float level);

    // Filter
    void setCutoff(float frequency);
    void setResonance(float resonance);

    // Envelope
    void setAttack(float seconds);
    void setDecay(float seconds);
    void setSustain(float level);
    void setRelease(float seconds);

    // Global
    void setMasterVolume(float volume);
};
