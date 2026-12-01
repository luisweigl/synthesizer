#include "lfo.hpp"
#include <cmath>

LFO::LFO(float sampleRate) : depth(0.0f), phase(0.0f), value(0.0f) {
    this->sampleRate = sampleRate;
    this->oscillator = Oscillator();
    oscillator.setFrequency(0.0f);
}

void LFO::setTarget(LFOTarget target) { this->target = target; }

LFOTarget LFO::getTarget() const { return target; }

void LFO::setRate(float rate) { this->oscillator.setFrequency(rate); }

void LFO::setDepth(float depth) {
    this->depth = depth;
    oscillator.setLevel(depth);
}

void LFO::setWave(Waveform waveform) { oscillator.setWaveform(waveform); }

float LFO::getValue() { return value; }

void LFO::process() {
    phase += oscillator.getFrequency() / sampleRate;
    phase -= std::floor(phase);

    value = oscillator.getSample(phase);
}
