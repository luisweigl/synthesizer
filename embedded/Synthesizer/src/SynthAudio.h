#pragma once

#include "synth.hpp"
#include <Audio.h>

class SynthAudio : public AudioStream {
  private:
    Synthesizer &synth;

  public:
    explicit SynthAudio(Synthesizer &synth) : AudioStream(0, nullptr), synth(synth) {}

    void update() override;
};