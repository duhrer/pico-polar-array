#ifndef _ANIMATIONS_SIMPLE_
#define _ANIMATIONS_SIMPLE_

#include <cstdlib>

#include "../common_constants.hpp"
#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"

class SimpleAnimation : public Animation {
    private:
        int pixel_index = -1;
    public:
        bool animate(struct State *state) override {
            pixel_index = pixel_index + 1;
            if (pixel_index < 241) {
                draw(state);
                return true;
            }
            else {
                clear_buffer(state);
                pixel_index = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (pixel_index == 0) {
                clear_buffer(state);
            }

            // TODO: Add rainbow handling
            state->colour_channel_buffer[TOTAL_NEOPIXELS-pixel_index] = state->mono_colour_channels;
        };
};

#endif /* _ANIMATIONS_SIMPLE_ */