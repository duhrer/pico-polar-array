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

struct ColourChannels scaleColourChannels(struct ColourChannels originalChannels, int percentage) {
    struct ColourChannels scaledColourChannels;

    scaledColourChannels.r = originalChannels.r * percentage / 100;
    scaledColourChannels.g = originalChannels.g * percentage / 100;
    scaledColourChannels.b = originalChannels.b * percentage / 100;

    return scaledColourChannels;
}

// Return the full colour, scaled to the current brightness.
uint32_t scaledColourFromChannels(struct State* state, struct ColourChannels channels) {

    int brightness_percentage = (100 * (state->max_brightness) / 255);

    struct ColourChannels scaledColourChannels = scaleColourChannels(channels, brightness_percentage);

    // WW RR GG BB, and the convention is to set WW equal to RR if there are
    // only three channels.
    uint32_t colour = (scaledColourChannels.r << 24) | (scaledColourChannels.r << 16) | (scaledColourChannels.g << 8) | scaledColourChannels.b;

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