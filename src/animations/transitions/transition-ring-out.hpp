#ifndef _TRANSITIONS_RING_OUT_
#define _TRANSITIONS_RING_OUT_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_ring.hpp"
#include "../../drawing/colours.hpp"

class TransitionRingOutAnimation : public Animation {
    private:
        int ring_index = -1;

        ColourChannels fill_colour = BLACK;
    public:
        TransitionRingOutAnimation() {
            ticks_per_frame = 10;
        }

        TransitionRingOutAnimation(ColourChannels channels) {
            fill_colour = channels;
            ticks_per_frame = 10;
        }

        bool animate(struct State *state) override {
            ring_index++;

            if (ring_index > 8) {
                ring_index = -1;

                return false;
            }
            else {
                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            fillRing(state, fill_colour, ring_index);
        };
};

#endif /* _TRANSITIONS_RING_OUT_ */