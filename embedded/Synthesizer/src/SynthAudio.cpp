#include "SynthAudio.h"

void SynthAudio::update() {
    audio_block_t *block = allocate();

    if (!block) {
        return;
    }

    for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
        float sample = synth.getSample();

        if (sample > 1.0f)
            sample = 1.0f;
        if (sample < -1.0f)
            sample = -1.0f;

        block->data[i] = static_cast<int16_t>(sample * 32767.0f);
    }

    transmit(block);
    release(block);
}