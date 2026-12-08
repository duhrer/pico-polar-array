#ifndef _ANIMATIONS_EYE_OPEN_
#define _ANIMATIONS_EYE_OPEN_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_polar.hpp"
#include "../../drawing/colour_channels.hpp"

class EyeOpenAnimation : public Animation {
    private:
        int cycles = 0;

        struct PolarCoords centre = { 0.0, 0.0 };
        struct PolarCoords gleam = { 1, 315.0 };
        struct PolarCoords upper_lid = { 25.0, 270.0 };
        struct PolarCoords lower_lid = { 30.0, 90.0 };

        double eyelid_radius = 40;
    public:

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 40) {
                cycles = 0;
                upper_lid.radius = 25;
                lower_lid.radius = 30;
                return false;
            }
            else {
                upper_lid.radius++;
                lower_lid.radius++;

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            // Whites of the eye
            fillPolarCircle(state, WHITE, &centre, 9, REPLACE_COLOURS);

            fillPolarCircle(state, BLACK, &centre, 5, REPLACE_COLOURS);
            fillPolarCircle(state, BLUE, &centre, 5, REPLACE_COLOURS);
            fillPolarCircle(state, BLACK, &centre, 3, REPLACE_COLOURS);

            fillPolarCircle(state, WHITE, &gleam, 0.5, REPLACE_COLOURS);

            fillPolarCircle(state, BLACK, &upper_lid, eyelid_radius, REPLACE_COLOURS);
            fillPolarCircle(state, BLACK, &lower_lid, eyelid_radius, REPLACE_COLOURS);
        };
};

#endif /* _ANIMATIONS_EYE_OPEN_ */