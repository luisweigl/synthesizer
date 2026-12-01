#pragma once

enum Waveform { Sine, Triangle, Sawtooth, Pulse };

class Oscillator {
  private:
    Waveform waveform;
    float frequency;
    int octave;
    int semitone;
    float detune;
    float pulseWidth;
    float level;

  public:
    Oscillator();

    void setWaveform(Waveform waveform);
    void setOctave(int octave);
    void setSemitone(int semitone);
    void setDetune(float detune);
    void setLevel(float level);
    void setPulseWidth(float pulse_width);
    float getFrequency() const;
    void setFrequency(float frequency);
    void setPitch(float baseFrequency);

    float getSample(float phase) const;
};