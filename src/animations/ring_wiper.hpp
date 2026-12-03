#ifndef _ANIMATIONS_RING_WIPER_
#define _ANIMATIONS_RING_WIPER_

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_ring.hpp"

class RingWiperAnimation : public Animation {
    private:
        int cycles = 0;
    public:

        RingWiperAnimation(int ticks, bool ephemeral) : Animation (ticks, ephemeral) {            
        }

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 240) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            // TODO: Add support for rainbow mode

            // Ring 0 is constantly lit.
            setRingPixelColourChannels(state, state->mono_colour_channels, 0, 0);

            // Everything else expands
            for (int ring_index = 1; ring_index < 9; ring_index++) {
                RingDef ring_def = ring_defs[ring_index];
                int ring_length = (ring_def.end_index - ring_def.start_index) + 1;

                int pixels_to_light = ((100 * (cycles%61)/60) * ring_length)/100;

                fillRingSection(state, state->mono_colour_channels, ring_index, 0, pixels_to_light);
            }
        };
};

#endif /* _ANIMATIONS_RING_WIPER_ */