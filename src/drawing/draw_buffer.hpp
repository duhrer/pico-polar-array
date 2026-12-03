#ifndef _DRAW_BUFFER_H_
#define _DRAW_BUFFER_H_

#include "../common_constants.hpp"
#include "../state.hpp"
#include "colours.hpp"

#include "Adafruit_NeoPixel.hpp"

const struct ColourChannels BLACK = { 0, 0, 0 };

void draw_buffer(State* state, Adafruit_NeoPixel* neopixels) {
    for (int a = 0; a < TOTAL_NEOPIXELS; a++) {
        ColourChannels channels = state -> colour_channel_buffer[a];
        uint32_t colour = scaledColourFromChannels(state, channels);
        neopixels->setPixelColor(a, colour);
    }

    neopixels->show();
}

void fill_buffer(State* state, struct ColourChannels colour_channels) {
    for (int a = 0; a < TOTAL_NEOPIXELS; a++) {
        state->colour_channel_buffer[a] = colour_channels;
    }
}

void clear_buffer(State* state) {
    fill_buffer(state, BLACK);
}

#endif /* _DRAW_BUFFER_H_ */
