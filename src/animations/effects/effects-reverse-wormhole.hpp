#ifndef _EFFECTS_REVERSE_WORMHOLE_
#define _EFFECTS_REVERSE_WORMHOLE_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"

class EffectsReverseWormholeAnimation : public Animation {
    private:
        int cycles = -1;
    public:
        EffectsReverseWormholeAnimation() {
            ticks_per_frame = 5;
        };

        bool animate(struct State *state) override {
            cycles++;

            if (cycles > 240) {
                cycles = -1;

                return false;
            }
            else {
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            ColourChannels last_pixel_channels = state->colour_channel_buffer[240];
            for (int index = 240; index > 0; index--) {
                state->colour_channel_buffer[index] = state->colour_channel_buffer[index - 1];
            }

            state->colour_channel_buffer[0] = last_pixel_channels;
        };
};

#endif /* _EFFECTS_REVERSE_WORMHOLE_ */