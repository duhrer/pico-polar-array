#ifndef _ANIMATIONS_RAINBOW_POLAR_DISTORTED_
#define _ANIMATIONS_RAINBOW_POLAR_DISTORTED_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

class RainbowPolarDistortedAnimation : public Animation {
    private:
        PolarCoords red_coords   = { 4.0,  90 };
        PolarCoords green_coords = { 4.0, 210 };
        PolarCoords blue_coords  = { 4.0, 330 };

        int cycles = -1;
    public:
        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 360) {
                cycles = -1;
                red_coords.angle = 90;
                green_coords.angle = 210;
                blue_coords.angle = 330;
                
                return false;
            }
            else {
                red_coords.angle++;
                blue_coords.angle++;
                green_coords.angle++;

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            if (cycles == 0) {
                clear_buffer(state);
            }
            else {
                // Distort the existing drawing first.
                ColourChannels zeroth_pixel_channels = state->colour_channel_buffer[0];
                for (int index = 0; index < 240; index++) {
                    state->colour_channel_buffer[index] = state->colour_channel_buffer[index + 1];
                }

                state->colour_channel_buffer[240] = zeroth_pixel_channels;
            }

            fillPolarCircle(state, RED, &red_coords, 5, AVERAGE_COLOURS);
            fillPolarCircle(state, BLUE, &blue_coords, 5, AVERAGE_COLOURS);
            fillPolarCircle(state, GREEN, &green_coords, 5, AVERAGE_COLOURS);
        };
};

#endif /* _ANIMATIONS_RAINBOW_POLAR_DISTORTED_ */