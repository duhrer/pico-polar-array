#ifndef _TRANSITIONS_POLAR_MIX_OUT_
#define _TRANSITIONS_POLAR_MIX_OUT_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_polar.hpp"
#include "../../drawing/colours.hpp"

// TODO: Come up with a way to use the current mono colour from the state
// instead of a hard-coded colour.
class TransitionPolarMixOutAnimation : public Animation {
    private:
        int cycles = 0;

        PolarCoords centre = { 0.0, 0.0 };

        ColourChannels fill_colour = scaleColourChannels(BLACK, 20);

        ColourMixMode mode = AVERAGE_COLOURS;
    public:
        TransitionPolarMixOutAnimation() {
            ticks_per_frame = 10;
        }

        TransitionPolarMixOutAnimation(ColourChannels channels) {
            fill_colour = scaleColourChannels(channels, 20);
            ticks_per_frame = 10;
        }

        TransitionPolarMixOutAnimation(ColourChannels channels, ColourMixMode mode) {
            fill_colour = scaleColourChannels(channels, 20);
            ticks_per_frame = 10;
            this->mode = mode;
        };

        bool animate(struct State *state) override {
            cycles++;

            // We overshoot a bit to ensure that we fully wipe the circle.
            if (cycles > 14) {
                cycles = -1;

                return false;
            }
            else {
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            double fill_radius = fmin(9.0, cycles);

            fillPolarCircle(state, fill_colour, &centre, fill_radius, mode);
        };
};

#endif /* _TRANSITIONS_POLAR_MIX_OUT_ */