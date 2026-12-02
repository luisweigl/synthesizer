#include "synth.hpp"
#include <algorithm>

Synthesizer::Synthesizer(float sampleRate)
    : midiQueue(QUEUE), filter(sampleRate), lfo(sampleRate), level(0.5f) {
    envelope.setRelease(0.3f);
    for (Oscillator &oscillator : oscillators) {
        oscillator.setLevel(0.2f);
        oscillator.setWaveform(Pulse);
    }
    lfo.setRate(5.0f);
    lfo.setDepth(0.0f);
    lfo.setWave(Sine);
    lfo.setTarget(PWM);
}

void Synthesizer::noteOn(int note, int velocity) {
    for (Voice &voice : voices) {
        if (voice.getState() == Disabled) {
            voice.noteOn(note);
            break;
        }
    }
}

void Synthesizer::noteOff(int note) {
    for (Voice &voice : voices) {
        if (voice.getState() != Disabled && voice.getState() != Release &&
            voice.getNote() == note) {
            voice.noteOff();
            break;
        }
    }
}

float Synthesizer::getSample() {
    float sample = 0.0;

    // Advance once per audio frame so every voice shares the same vibrato.
    lfo.process();
    const float pitchModulation = lfo.getTarget() == Pitch ? lfo.getValue() : 0.0f;

    const float pwm = lfo.getTarget() == PWM ? lfo.getValue() : 0.0f;

    for (std::size_t j = 0; j < oscillators.size(); ++j) {
        oscillators[j].setDetune(baseDetune[j] + pitchModulation);
        oscillators[j].setPulseWidth(0.5f + pwm);
    }

    for (Voice &voice : voices) {
        sample += voice.getSample(oscillators, envelope);
    }

    sample *= level;

    sample = filter.process(sample);
    sample = std::clamp(sample, -1.0f, 1.0f);

    return sample;
}

void Synthesizer::setWaveform(OscillatorId osc, Waveform waveform) {
    oscillators[osc].setWaveform(waveform);
}
void Synthesizer::setOctave(OscillatorId osc, int octave) { oscillators[osc].setOctave(octave); }
void Synthesizer::setDetune(OscillatorId osc, float cents) {
    baseDetune[osc] = cents;
    oscillators[osc].setDetune(cents);
}
void Synthesizer::setPulseWidth(OscillatorId osc, float width) {
    oscillators[osc].setPulseWidth(width);
}
void Synthesizer::setOscillatorLevel(OscillatorId osc, float level) {
    oscillators[osc].setLevel(level);
}

// Filter
void Synthesizer::setCutoff(float frequency) { filter.setCutoff(frequency); }
void Synthesizer::setResonance(float resonance) { filter.setResonance(resonance); }

// Envelope
void Synthesizer::setAttack(float seconds) { envelope.setAttack(seconds); }
void Synthesizer::setDecay(float seconds) { envelope.setDecay(seconds); }
void Synthesizer::setSustain(float level) { envelope.setSustain(level); }
void Synthesizer::setRelease(float seconds) { envelope.setRelease(seconds); }

// Global
void Synthesizer::setMasterVolume(float volume) { level = volume; }
