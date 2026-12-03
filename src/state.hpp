#ifndef _STATE_H_
#define _STATE_H_

#include <stdint.h>

#include "common_constants.hpp"
#include "drawing/colour_channels.hpp"

struct State {
    // Whether to keep running
    bool keep_running;

    // Whether to light the lights
    bool is_lit;

    // Brightness as a percentage from 0 to 100
    uint8_t max_brightness;

    // How often to process animations
    int ms_between_ticks;

    // Selected "mono" colour, null for full colour modes.
    struct ColourChannels mono_colour_channels;

    struct ColourChannels colour_channel_buffer[TOTAL_NEOPIXELS];
};

void increase_brightness(struct State* state);
void decrease_brightness(struct State* state);

void increase_speed(struct State* state);
void decrease_speed(struct State* state);

#endif /* _STATE_H_ */
