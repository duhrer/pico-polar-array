#ifndef _ANIMATIONS_EYE_CLOSE_
#define _ANIMATIONS_EYE_CLOSE_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_polar.hpp"
#include "../../drawing/colour_channels.hpp"

class EyeCloseAnimation : public Animation {
    private:
        int cycles = 0;

        struct PolarCoords upper_lid = { 65.0, 270.0 };
        struct PolarCoords lower_lid = { 70.0, 90.0 };

        double eyelid_radius = 40;
    public:

        bool animate(struct State *state) override {
            cycles++;
            if (cycles >= 40) {
                cycles = 0;

                upper_lid.radius = 65;
                lower_lid.radius = 70;
                return false;
            }
            else {
                upper_lid.radius--;
                lower_lid.radius--;

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            fillPolarCircle(state, BLACK, &upper_lid, eyelid_radius, REPLACE_COLOURS);
            fillPolarCircle(state, BLACK, &lower_lid, eyelid_radius, REPLACE_COLOURS);
        };
};

#endif /* _ANIMATIONS_EYE_CLOSE_ */