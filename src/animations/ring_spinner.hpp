#ifndef _ANIMATIONS_RING_SPINNER_
#define _ANIMATIONS_RING_SPINNER_

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_ring.hpp"
#include "../drawing/colours.hpp"

class RingSpinAnimation : public Animation {
    private:
        int pixel_offsets[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        int cycles = 0;
    public:

        RingSpinAnimation(int ticks, bool ephemeral) : Animation (ticks, ephemeral) {           
        }

        RingSpinAnimation() : Animation(50, false) {
        }

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 240) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                for (int ring_index = 1; ring_index < 9; ring_index++) {
                    RingDef ring_def = ring_defs[ring_index];
                    int ring_length = (ring_def.end_index - ring_def.start_index) + 1;
                    int proportional_offset = ((100 * (cycles%60) / 59) * ring_length)/100;
                    pixel_offsets[ring_index] = proportional_offset;
                }

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            // TODO: add handling for rainbow mode
            clear_buffer(state);

            // Ring 0 is constantly lit.
            setRingPixelColourChannels(state, state->mono_colour_channels, 0, 0);

            // Everything else moves
            for (int ring_index = 1; ring_index < 9; ring_index++) {
                int ring_pixel_index = pixel_offsets[ring_index];

                RingDef ring_def = ring_defs[ring_index];
                int ring_length = (ring_def.end_index - ring_def.start_index) + 1;

                int second_ring_pixel_index = (ring_pixel_index + (ring_length/2)) % ring_length;

                setRingPixelColourChannels(state, state->mono_colour_channels, ring_index, ring_pixel_index);    
                setRingPixelColourChannels(state, state->mono_colour_channels, ring_index, second_ring_pixel_index);                                
            }
        };
};

#endif /* _ANIMATIONS_RING_SPINNER_ */