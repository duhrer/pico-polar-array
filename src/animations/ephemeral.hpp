#ifndef _ANIMATIONS_EPHEMERAL_
#define _ANIMATIONS_EPHEMERAL_

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"

// Used to test the wiring for lights and to confirm that ephemeral animations
// are only run once.

class EphemeralAnimation : public Animation {
    private:
        int pixel_index = -1;
    public:
        EphemeralAnimation() : Animation(1,true) {
        }

        bool animate(struct State *state) override {
            pixel_index = pixel_index + 1;
            if (pixel_index < 241) {
                draw(state);
                return true;
            }
            else {
                pixel_index = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (pixel_index == 0) {
                clear_buffer(state);
            }

            // TODO: Add support for rainbow mode
            state->colour_channel_buffer[pixel_index] = state->mono_colour_channels;
        };
};

#endif /* _ANIMATIONS_EPHEMERAL_ */