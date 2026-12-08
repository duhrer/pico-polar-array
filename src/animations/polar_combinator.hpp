#ifndef _ANIMATIONS_POLAR_COMBINATOR_
#define _ANIMATIONS_POLAR_COMBINATOR_

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colour_channels.hpp"

/*

    Animation to test functions that calculate polar coordinates relative to the
    center for a body that orbits a set of (centrist) polar coordinates.

*/

class PolarCombinatorAnimation : public Animation {
    private:
        int cycles = 0;

        struct PolarCoords planet = { 5.0, 45.0 };
        double planet_angle_delta = 1;

        struct PolarCoords moon = { 3.0, 90 };
        double moon_angle_delta = 5;
    public:

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 360) {
                cycles = 0;
                planet.angle = 45.0;
                moon.angle = 90;
                return false;
            }
            else {
                planet.angle += planet_angle_delta;
                moon.angle += moon_angle_delta;

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            // TODO: Add colour logic for rainbow modes

            // The planets
            struct PolarCoords second_planet = { planet.radius, planet.angle + 120 };
            struct PolarCoords third_planet = { planet.radius, planet.angle + 240 };

            fillPolarCircle(state, WHITE, &planet, 0.5);
            fillPolarCircle(state, WHITE, &second_planet, 0.5);
            fillPolarCircle(state, WHITE, &third_planet, 0.5);

            // The moons
            struct PolarCoords first_moon = combinePolarCoordinates(&planet, &moon);
            struct PolarCoords second_moon = combinePolarCoordinates(&second_planet, &moon);
            struct PolarCoords third_moon = combinePolarCoordinates(&third_planet, &moon);
            fillPolarCircle(state, RED, &first_moon, 0.5);
            fillPolarCircle(state, RED, &second_moon, 0.5);
            fillPolarCircle(state, RED, &third_moon, 0.5);
        };
};



#endif /* _ANIMATIONS_POLAR_COMBINATOR_ */
