#ifndef _TRANSITIONS_WIPE_
#define _TRANSITIONS_WIPE_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_polar.hpp"
#include "../../drawing/colours.hpp"

class TransitionWipeAnimation : public Animation {
    private:
        double start_angle = 0;
        double end_angle = 0;

        ColourChannels fill_colour = BLACK;
    public:
        TransitionWipeAnimation() {}

        TransitionWipeAnimation(ColourChannels channels) {
            fill_colour = channels;
        }

        bool animate(struct State *state) override {
            end_angle += 6;

            if (end_angle > 360) {
                end_angle = 0;

                return false;
            }
            else {
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            fillPolarWedge(state, fill_colour, start_angle, end_angle, REPLACE_COLOURS);
        };
};

#endif /* _TRANSITIONS_WIPE_ */