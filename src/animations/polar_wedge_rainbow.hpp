#ifndef _ANIMATIONS_POLAR_WEDGE_RAINBOW_
#define _ANIMATIONS_POLAR_WEDGE_RAINBOW_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

// Simple animation to test the polar "wedge" drawing functions.

class PolarWedgeRainbowAnimation : public Animation {
    private:
        struct PolarCoords coords = { 4.0, 0 };

        int cycles = 0;

        int band_width = 120;

        double red_angle = 45;
        int red_angle_delta = 1;

        double green_angle = 165;
        int green_angle_delta = 2;

        double blue_angle = 285;
        int blue_angle_delta = 5;

    public:
        bool animate(struct State *state) override {
            cycles++;
            // Run for two "laps"
            if (cycles >= 720) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                red_angle = standardise_angle(red_angle + red_angle_delta);
                green_angle = standardise_angle(green_angle + green_angle_delta);
                blue_angle = standardise_angle(blue_angle + blue_angle_delta);

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            double red_start_angle = red_angle - (band_width /2);
            double red_end_angle = red_angle + (band_width/2);

            fillPolarWedge(state, RED, red_start_angle, red_end_angle);

            double green_start_angle = green_angle - (band_width /2);
            double green_end_angle = green_angle + (band_width/2);

            fillPolarWedge(state, GREEN, green_start_angle, green_end_angle);

            double blue_start_angle = blue_angle - (band_width /2);
            double blue_end_angle = blue_angle + (band_width/2);

            fillPolarWedge(state, BLUE, blue_start_angle, blue_end_angle);
        };
};

#endif /* _ANIMATIONS_POLAR_WEDGE_RAINBOW_ */