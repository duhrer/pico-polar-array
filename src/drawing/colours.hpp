#ifndef _COLOURS_H_
#define _COLOURS_H_

#include "../common_constants.hpp"
#include "../state.hpp"
#include <math.h>

#include "colour_channels.hpp"

struct ColourChannels channelsFromColour(uint32_t colour) {

    uint8_t g = (colour >> 24) & 255;
    uint8_t r = (colour >> 16) & 255;
    uint8_t b = (colour >> 8)  & 255;

    struct ColourChannels colourChannels = { r, g, b };
    return colourChannels;
}

// Return the full colour, scaled to the current brightness.
uint32_t scaledColourFromChannels(struct State* state, struct ColourChannels channels) {
    uint32_t colour = (channels.r << 24) | (channels.r << 16) | (channels.g << 8) | channels.b;

    return colour;
}

struct ColourChannels sumChannelColours(struct ColourChannels colour1, struct ColourChannels colour2) {
    struct ColourChannels combined;

    combined.r = fmin(colour1.r + colour2.r, MAX_BRIGHTNESS);
    combined.g = fmin(colour1.g + colour2.g, MAX_BRIGHTNESS);
    combined.b = fmin(colour1.b + colour2.b, MAX_BRIGHTNESS);

    return combined;
}

#endif /* _COLOURS_H_ */