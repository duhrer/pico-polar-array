#ifndef _ANIMATIONS_POLAR_OSCILLATOR_
#define _ANIMATIONS_POLAR_OSCILLATOR_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

class PolarOscillatorAnimation : public Animation {
    private:
        struct PolarCoords coords = { 4.0, 0 };

        int cycles = 0;

        int max_distance_from_centre = 12;
        int fill_radius = 4;

    public:
        bool animate(struct State *state) override {
            cycles++;

            if (cycles >= 240) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                coords.angle++;

                double radians = coords.angle * (M_PI / 180);
                double sine = sin(radians);

                coords.radius = abs(sine) * max_distance_from_centre;
                if (sine < 0) {
                    coords.angle = standardise_angle(coords.angle + 180);
                }

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            struct ColourChannels scaledColour = scaleColourChannels(state->mono_colour_channels, 33);

            struct PolarCoords second_body = { coords.radius, coords.angle + 120 };
            struct PolarCoords third_body = { coords.radius, coords.angle + 240 };

            fillPolarCircle(state, scaledColour, &coords, fill_radius);
            fillPolarCircle(state, scaledColour, &second_body, fill_radius);
            fillPolarCircle(state, scaledColour, &third_body, fill_radius);
        };
};

#endif /* _ANIMATIONS_POLAR_OSCILLATOR_ */