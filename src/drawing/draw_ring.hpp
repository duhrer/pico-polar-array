#ifndef _DRAW_RING_H_
#define _DRAW_RING_H_

#include "../state.hpp"
#include "colours.hpp"
#include "colour_mix_mode.hpp"

/*

    "ring" layout, where all pixels are tracked in terms of ring and index.
    Ring 0 is the innermost ring.

    0: 01 pixel,  index 240
    1: 08 pixels, index 232-239
    2: 12 pixels, index 220-231
    3: 16 pixels, index 204-219
    4: 24 pixels, index 180-203
    5: 32 pixels, index 148-179
    6: 40 pixels, index 108-147
    7: 48 pixels, index 60-107
    8: 60 pixels, index 0-59

*/


struct RingDef {
    int start_index;
    int end_index;
} RindDef;

const RingDef ring_defs[9] = {
    { 240, 240 }, //  1 pixel
    { 232, 239 }, //  8 pixels
    { 220, 231 }, // 12 pixels
    { 204, 219 }, // 16 pixels
    { 180, 203 }, // 24 pixels
    { 148, 179 }, // 32 pixels
    { 108, 147 }, // 40 pixels
    {  60, 107 }, // 48 pixels
    {   0,  59 }  // 60 pixels
};

void setRingPixelColourChannels(struct State *state, struct ColourChannels colour_channels, int ringIndex, int pixelIndex, ColourMixMode mode) {
    RingDef ring_def = ring_defs[ringIndex];

    int pixel_index = ring_def.start_index + pixelIndex;
    if (pixel_index <= ring_def.end_index) {
        ColourChannels mixed_colour_channels = mixChannelColours(state->colour_channel_buffer[pixel_index], colour_channels, mode);
        state->colour_channel_buffer[pixel_index] = mixed_colour_channels;
    }
}

void setRingPixelColourChannels(struct State *state, struct ColourChannels colour_channels, int ringIndex, int pixelIndex) {
    setRingPixelColourChannels(state, colour_channels, ringIndex, pixelIndex, REPLACE_COLOURS);
}

struct ColourChannels getRingPixelColourChannels(struct State *state, int ringIndex, int pixelIndex) {
    RingDef ring_def = ring_defs[ringIndex];

    int pixel_index = ring_def.start_index + pixelIndex;
    if (pixel_index <= ring_def.end_index) {
        return state->colour_channel_buffer[pixel_index];
    }

    return BLACK;
}

void fillRing(struct State *state, struct ColourChannels colourChannels, int ringIndex, ColourMixMode mode) {
    RingDef ring_def = ring_defs[ringIndex];
    for (int pixel_index = ring_def.start_index; pixel_index <= ring_def.end_index; pixel_index++) {
        ColourChannels mixed_colour = mixChannelColours(state->colour_channel_buffer[pixel_index], colourChannels, mode);
        state->colour_channel_buffer[pixel_index] = mixed_colour;
    }    
}


void fillRing(struct State *state, struct ColourChannels colourChannels, int ringIndex) {
    fillRing(state, colourChannels, ringIndex, REPLACE_COLOURS);
}

void fillRingSection(struct State *state, struct ColourChannels colourChannels, int ringIndex, int startPixelIndex, int endPixelIndex, ColourMixMode mode) {
    RingDef ring_def = ring_defs[ringIndex];
    for (int pixel_index = ring_def.start_index + startPixelIndex; pixel_index <= ring_def.start_index + endPixelIndex; pixel_index++) {
        ColourChannels mixed_colour = mixChannelColours(state->colour_channel_buffer[pixel_index], colourChannels, mode);
        state->colour_channel_buffer[pixel_index] = mixed_colour;
    }        
}

void fillRingSection(struct State *state, struct ColourChannels colourChannels, int ringIndex, int startPixelIndex, int endPixelIndex) {
    fillRingSection(state, colourChannels, ringIndex, startPixelIndex, endPixelIndex, REPLACE_COLOURS);
}


#endif /* _DRAW_RING_H_ */