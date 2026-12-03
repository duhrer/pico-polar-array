#include "state.hpp"
#include "common_constants.hpp"

#ifndef BRIGHTNESS_DELTA
#define BRIGHTNESS_DELTA 4
#endif

void increase_brightness(struct State* state) {
    if ((state->max_brightness) <= MAX_BRIGHTNESS - BRIGHTNESS_DELTA) {
        state->max_brightness += BRIGHTNESS_DELTA;
    }
}

void decrease_brightness(struct State* state) {
    if ((state->max_brightness) >= BRIGHTNESS_DELTA) {
        state->max_brightness -= BRIGHTNESS_DELTA;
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

void increase_speed(struct State* state) {
    if ((state->ms_between_ticks) >= (MIN_MS_PER_TICK + MS_PER_TICK_DELTA)) {
        state->ms_between_ticks -= MS_PER_TICK_DELTA;
    }
}

void decrease_speed(struct State* state) {
    if ((state->ms_between_ticks) <= (MAX_MS_PER_TICK - MS_PER_TICK_DELTA)) {
        state->ms_between_ticks += MS_PER_TICK_DELTA;
    }
}
