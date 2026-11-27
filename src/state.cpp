#include "state.hpp"

#ifndef MAX_BRIGHTNESS
#define MAX_BRIGHTNESS 75
#endif

#ifndef MIN_BRIGHTNESS
#define MIN_BRIGHTNESS 5
#endif

#ifndef BRIGHTNESS_DELTA
#define BRIGHTNESS_DELTA 5
#endif

void increase_brightness(struct state* state) {
    if ((state->brightness) <= MAX_BRIGHTNESS - BRIGHTNESS_DELTA) {
        state->brightness += BRIGHTNESS_DELTA;
    }
}

void decrease_brightness(struct state* state) {
    if ((state->brightness) >= MIN_BRIGHTNESS + BRIGHTNESS_DELTA) {
        state->brightness -= BRIGHTNESS_DELTA;
    }

}

#ifndef MIN_MS_PER_TICK
#define MIN_MS_PER_TICK 10
#endif

#ifndef MAX_MS_PER_TICK
#define MAX_MS_PER_TICK 1000
#endif

#ifndef MS_PER_TICK_DELTA
#define MS_PER_TICK_DELTA 10
#endif

void increase_speed(struct state* state) {
    if ((state->ms_between_ticks) >= (MIN_MS_PER_TICK + MS_PER_TICK_DELTA)) {
        state->ms_between_ticks -= MS_PER_TICK_DELTA;
    }
}

void decrease_speed(struct state* state) {
    if ((state->ms_between_ticks) <= (MAX_MS_PER_TICK - MS_PER_TICK_DELTA)) {
        state->ms_between_ticks += MS_PER_TICK_DELTA;
    }
}
