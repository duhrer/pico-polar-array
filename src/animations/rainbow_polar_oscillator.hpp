#ifndef _ANIMATIONS_RAINBOW_POLAR_OSCILLATOR_
#define _ANIMATIONS_RAINBOW_POLAR_OSCILLATOR_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

class RainbowPolarOscillatorAnimation : public Animation {
    private:
        struct PolarCoords coords = { 4.0, 0 };

        int cycles = 0;

        int max_distance_from_centre = 12;
        double fill_radius = 3;

        ColourChannels scaled_red = scaleColourChannels(RED, 5);
        ColourChannels scaled_green = scaleColourChannels(GREEN, 5);
        ColourChannels scaled_blue = scaleColourChannels(BLUE, 5);
        ColourChannels scaled_white = scaleColourChannels(WHITE, 5);

    public:
        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 360) {
                clear_buffer(state);
                cycles = 0;
                return false;
            }
            else {
                coords.angle++;

                // TODO: Reenable once we verify the basics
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
            if (cycles == 0) {
                clear_buffer(state);
            }

            for (int a = 0; a < 6; a++) {
                ColourChannels colourChannels;

                if (cycles < 180) {
                    switch(a % 3) {
                        case 0:
                            colourChannels = scaled_red;
                            break;
                        case 1:
                            colourChannels = scaled_blue;
                            break;
                        case 2:
                            colourChannels = scaled_green;
                            break;
                    }
                }
                else {
                    colourChannels = scaled_white;
                }

                struct PolarCoords single_body_coords = { coords.radius, coords.angle + (60 * a)};

                fillPolarCircle(state, colourChannels, &single_body_coords, fill_radius);
            }
        };
};

#endif /* _ANIMATIONS_RAINBOW_POLAR_OSCILLATOR_ */