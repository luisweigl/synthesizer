#include "oscillator.hpp"
#include "waves.hpp"
#include <cmath>

Oscillator::Oscillator()
    : waveform(Waveform::Sine), octave(0), semitone(0), detune(0), level(0), pulseWidth(0.5f) {}

void Oscillator::setWaveform(Waveform waveform) { this->waveform = waveform; }

void Oscillator::setOctave(int octave) { this->octave = octave; }

void Oscillator::setSemitone(int semitone) { this->semitone = semitone; }

void Oscillator::setDetune(float detune) { this->detune = detune; }

void Oscillator::setLevel(float level) { this->level = level; }

void Oscillator::setPulseWidth(float pulseWidth) { this->pulseWidth = pulseWidth; }

float Oscillator::getFrequency() const { return frequency; }

void Oscillator::setFrequency(float frequency) { this->frequency = frequency; }

void Oscillator::setPitch(float baseFrequency) {
    float shift = octave * 12.0f + semitone + detune / 100.0f;

    frequency = baseFrequency * std::pow(2.0f, shift / 12.0f);
}

float Oscillator::getSample(float phase) const {
    switch (waveform) {
    case Waveform::Sine:
        return sine_wave(level, phase);
        break;
    case Waveform::Sawtooth:
        return saw_wave(level, phase);
        break;
    case Waveform::Pulse:
        return pulse_wave(level, phase, pulseWidth);
        break;
    case Waveform::Triangle:
        return triangle_wave(level, phase);
        break;
    }

    return 0.0f;
}