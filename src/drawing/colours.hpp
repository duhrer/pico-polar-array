#ifndef _COLOURS_H_
#define _COLOURS_H_

#include "../common_constants.hpp"
#include "../state.hpp"
#include <math.h>

#include "colour_channels.hpp"
#include "colour_mix_mode.hpp"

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

struct ColourChannels invertColour(struct ColourChannels original_colour) {
    ColourChannels inverted_colour = {
        (uint8_t) 255 - original_colour.r,
        (uint8_t) 255 - original_colour.g,
        (uint8_t) 255 - original_colour.b
    };

    return inverted_colour;
}

struct ColourChannels sumChannelColours(struct ColourChannels existing_colour, struct ColourChannels new_colour) {
    struct ColourChannels combined;

    combined.r = fmin(existing_colour.r + new_colour.r, MAX_BRIGHTNESS);
    combined.g = fmin(existing_colour.g + new_colour.g, MAX_BRIGHTNESS);
    combined.b = fmin(existing_colour.b + new_colour.b, MAX_BRIGHTNESS);

    return combined;
}

struct ColourChannels averageChannelColours(struct ColourChannels existing_colour, struct ColourChannels new_colour) {
    struct ColourChannels combined;

    combined.r = (existing_colour.r + new_colour.r) / 2;
    combined.g = (existing_colour.g + new_colour.g) / 2;
    combined.b = (existing_colour.b + new_colour.b) / 2;

    return combined;
}

struct ColourChannels mixChannelColours(struct ColourChannels existing_colour, struct ColourChannels new_colour, ColourMixMode mode) {
    if (mode == SUM_COLOURS) {
        return sumChannelColours(existing_colour, new_colour);
    }
    else if (mode == AVERAGE_COLOURS) {
        return averageChannelColours(existing_colour, new_colour);
    }

    return new_colour;
}

#endif /* _COLOURS_H_ */