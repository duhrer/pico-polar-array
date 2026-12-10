#ifndef _ANIMATIONS_RING_PULSING_
#define _ANIMATIONS_RING_PULSING_

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_ring.hpp"
#include "../drawing/colours.hpp"
#include "../drawing/colour_mix_mode.hpp"


// Somewhat underwhelming attempt to recreate double ring logic from previous setup.
class RingPulsingAnimation : public Animation {
    private:
        int cycles = 0;
        int colour_percentage;

    public:

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 360) {
                cycles = 0;
                return false;
            }
            else {
                double radians = cycles * (M_PI / 180);
                colour_percentage = (int) (50 + (sin(radians) * 50));

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);
            
            ColourChannels outer_ring_colour = scaleColourChannels(state->mono_colour_channels, colour_percentage);
            ColourChannels inner_ring_colour = scaleColourChannels(state->mono_colour_channels, 100 - colour_percentage);

            fillRing(state, outer_ring_colour, 8);
            fillRing(state, inner_ring_colour, 3);
        };
};

#endif /* _ANIMATIONS_RING_PULSING_ */