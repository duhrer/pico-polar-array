#ifndef _STATE_H_
#define _STATE_H_

#include <stdint.h>

struct state {
    // Whether to keep running
    bool keep_running;

    // Whether to light the lights
    bool is_lit;

    // Brightness as a percentage from 0 to 100
    uint8_t brightness;

    // How often to process animations
    int ms_between_ticks;

    // TODO: Some way to indicate the current animation and any controllable
    // attributes of same.
};

void increase_brightness(struct state* state);
void decrease_brightness(struct state* state);

void increase_speed(struct state* state);
void decrease_speed(struct state* state);

#endif /* _STATE_H_ */
