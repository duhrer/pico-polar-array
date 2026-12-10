#ifndef _ANIMATIONS_POLAR_STARFIELD_
#define _ANIMATIONS_POLAR_STARFIELD_

#include <list>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"

// Janky starfield simulation, retained for reference.
class PolarStarfieldAnimation : public Animation {
    private:
        std::list<PolarCoords *> star_coords;

        int cycles = -1;

        double radius_delta = 0.75;
        double event_horizon = 1.25;
       
        int stars_per_cycle = 4;
        int max_stars = 28;

        double star_radius = 1.0;

    public:
        PolarStarfieldAnimation() : Animation(5, true) {};

        bool animate(struct State *state) override {
            cycles++;

            if (cycles > 120) {
                cycles = -1;

                // Remove all remaining stars
                star_coords.clear();

                return false;
            }
            else {
                // Move existing stars out from the centre.
                for (PolarCoords *coords : star_coords) {
                    coords->radius = coords->radius + radius_delta;
                    // % 8 doesn't work for doubles without a cast and I'm lazy....
                    while (coords->radius > 8) { coords->radius -= 8; };
                }
                
                if ((cycles % 2 == 0) && star_coords.size() < max_stars) {
                    // Add more stars, but space them out
                    int angle = 0;
                    for (int a = 0; a < stars_per_cycle; a++) {
                        angle += 90 + (45 - (rand() %  45));
                        star_coords.push_back(new PolarCoords(event_horizon, angle));
                    }           
                }

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            // Go through the list of stars, drawing each
            for (PolarCoords *coords : star_coords) {
                if (coords->radius > event_horizon) {
                    fillPolarCircle(state, state->mono_colour_channels, coords, star_radius);
                }
            }
        };
};

#endif /* _ANIMATIONS_POLAR_STARFIELD_ */