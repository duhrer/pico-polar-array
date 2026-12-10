#ifndef _EFFECTS_WORMHOLE_
#define _EFFECTS_WORMHOLE_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"

class EffectsWormholeAnimation : public Animation {
    private:
        int cycles = -1;
    public:
        EffectsWormholeAnimation() {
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
            ColourChannels zeroth_pixel_channels = state->colour_channel_buffer[0];
            for (int index = 0; index < 240; index++) {
                state->colour_channel_buffer[index] = state->colour_channel_buffer[index + 1];
            }

            state->colour_channel_buffer[240] = zeroth_pixel_channels;
        };
};

#endif /* _EFFECTS_WORMHOLE_ */