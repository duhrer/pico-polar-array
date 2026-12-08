#ifndef _COLOUR_CHANNELS_H_
#define _COLOUR_CHANNELS_H_

struct ColourChannels {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

const struct ColourChannels BLACK  = {   0,   0,   0 };
const struct ColourChannels WHITE  = { 255, 255, 255 };

const struct ColourChannels RED    = { 255,   0,   0 };

const struct ColourChannels ORANGE = { 255, 165,   0 };

const struct ColourChannels YELLOW = { 255, 255,   0 };

const struct ColourChannels GREEN  = {   0, 255,   0 };

const struct ColourChannels BLUE   = {   0,   0, 255 };

const struct ColourChannels INDIGO = { 128,   0, 255 };

const struct ColourChannels VIOLET = { 255,   0, 255 };

const struct ColourChannels LIGHT_GREEN     = { 128, 255, 128 };
const struct ColourChannels LIGHT_BLUE      = { 128, 128, 255 };
const struct ColourChannels LIGHTEST_BLUE   = { 192, 192, 255 };
const struct ColourChannels LIGHT_ORANGE    = { 255, 200,  24 };


#endif /* _COLOUR_CHANNELS_H_ */