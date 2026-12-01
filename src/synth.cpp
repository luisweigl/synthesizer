#include "synth.hpp"

Synthesizer::Synthesizer(float sampleRate)
    : midiQueue(QUEUE), filter(sampleRate), lfo(sampleRate), level(0.5f) {}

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
        oscillators[j].setDetune(pitchModulation);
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