#ifndef _ANIMATIONS_RING_SPINNER_
#define _ANIMATIONS_RING_SPINNER_

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_ring.hpp"
#include "../drawing/colours.hpp"
#include "../drawing/colour_mix_mode.hpp"

class RingSpinnerAnimation : public Animation {
    private:
        int pixel_offsets[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        int cycles = 0;
    public:

        RingSpinnerAnimation(int ticks, bool ephemeral) : Animation (ticks, ephemeral) {           
        }

        RingSpinnerAnimation() : Animation(5, false) {
        }

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 120) {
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
            if (cycles == 0) {
                clear_buffer(state);
            }

            ColourChannels scaled_colour_channels = scaleColourChannels(state->mono_colour_channels, 10);

            // Ring 0 is constantly lit.
            setRingPixelColourChannels(state, scaled_colour_channels, 0, 0, MIX_COLOURS);

            // Everything else moves
            for (int ring_index = 1; ring_index < 9; ring_index++) {
                int ring_pixel_index = pixel_offsets[ring_index];

                RingDef ring_def = ring_defs[ring_index];
                int ring_length = (ring_def.end_index - ring_def.start_index) + 1;

                int second_ring_pixel_index = (ring_pixel_index + (ring_length/2)) % ring_length;

                setRingPixelColourChannels(state, scaled_colour_channels, ring_index, ring_pixel_index, MIX_COLOURS);    
                setRingPixelColourChannels(state, scaled_colour_channels, ring_index, second_ring_pixel_index, MIX_COLOURS);                                
            }
        };
};

#endif /* _ANIMATIONS_RING_SPINNER_ */