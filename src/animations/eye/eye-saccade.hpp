#ifndef _ANIMATIONS_EYE_SACCADE_
#define _ANIMATIONS_EYE_SACCADE_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_polar.hpp"
#include "../../drawing/colour_channels.hpp"

class EyeSaccadeAnimation : public Animation {
    private:
        int cycles = -1;

        struct PolarCoords white_centre = { 0.0, 0.0 };

        struct PolarCoords pupil_centre = { 0.0, 180.0 };

        // relative to pupil centre
        struct PolarCoords gleam = { 1, 315.0 };
    public:

        bool animate(struct State *state) override {
            cycles++;
            if (cycles > 39) {
                cycles = -1;
                pupil_centre.radius = 0;
                pupil_centre.angle = 180;

                return false;
            }
            else {
                // Should increase from 0 to 9 (10 cycles), then back to 0 (9 cycles), then 0 to 9 in
                // the other direction (10 cycles), then back to 0 (9 cycles).
                pupil_centre.angle = cycles < 19 ? 180 : 0;

                if (cycles < 10) {
                    // o->
                    pupil_centre.radius += 1.0;
                }
                else if (cycles < 19) {
                    //  o<-
                    pupil_centre.radius -= 1.0;
                }
                else if (cycles < 29) {
                    // <-o
                    pupil_centre.radius += 1.0;
                }
                else if (cycles >= 29) {
                    // ->o
                    pupil_centre.radius -= 1.0;
                }
                
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            // White of the eye, always relative to the true centre.
            fillPolarCircle(state, WHITE, &white_centre, 9, REPLACE_COLOURS);

            // The pupil
            fillPolarCircle(state, BLACK, &pupil_centre, 5, REPLACE_COLOURS);
            fillPolarCircle(state, BLUE, &pupil_centre, 5, REPLACE_COLOURS);
            fillPolarCircle(state, BLACK, &pupil_centre, 3, REPLACE_COLOURS);

            // The gleam is relative to the pupil centre
            struct PolarCoords gleam_relative_to_centre = combinePolarCoordinates(&pupil_centre, &gleam);

            fillPolarCircle(state, WHITE, &gleam_relative_to_centre, 0.5, REPLACE_COLOURS);
        };
};

#endif /* _ANIMATIONS_EYE_SACCADE_ */