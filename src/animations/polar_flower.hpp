#ifndef _ANIMATIONS_POLAR_FLOWER_
#define _ANIMATIONS_POLAR_FLOWER_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

// Simple animation to test the polar "wedge" drawing functions.

class PolarFlowerAnimation : public Animation {
    private:
        struct PolarCoords centre_coords = { 0.0, 0 };

        int cycles = -1;

        double start_angle = 0;
        
        int petals = 8;

        double petal_angle = 360.0 / petals;

        ColourChannels centre_colour = { 255, 0, 0 };
        ColourChannels petal_colour = { 0, 255, 0 };
        ColourChannels petal_scaled_colour = scaleColourChannels(petal_colour, 50);

    public:
        bool animate(struct State *state) override {
            cycles++;

            // Pick random colours on startup.
            if (cycles % 10 == 0) {
                centre_colour = {
                    rand() % 256,
                    rand() % 256,
                    rand() % 256
                };

                petal_colour = {
                    255 - centre_colour.r,
                    255 - centre_colour.g,
                    255 - centre_colour.b
                };

                petal_scaled_colour = scaleColourChannels(petal_colour, 50);
            }

            // Run for one "lap"
            if (cycles >= 360) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                start_angle+=6;

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            for (int a = 0; a < petals; a++) {
                double angle = start_angle + (petal_angle * a);

                // The circular part of the "petal"
                struct PolarCoords petal_sphere_coords = { 7.0, angle };
                fillPolarCircle(state, petal_colour, &petal_sphere_coords, 2.0, REPLACE_COLOURS);


                // The tapered part of the "petal"
                double petal_start_angle = angle - 15;
                double petal_end_angle = angle + 15;
                fillPolarWedge(state, petal_scaled_colour, petal_start_angle, petal_end_angle, 4, 5, REPLACE_COLOURS);

                // The centre of the flower
                fillPolarCircle(state, centre_colour, &centre_coords, 2.5, REPLACE_COLOURS);
            }
        };
};

#endif /* _ANIMATIONS_POLAR_FLOWER_ */