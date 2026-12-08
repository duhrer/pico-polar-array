#ifndef _TRANSITIONS_RING_IN_
#define _TRANSITIONS_RING_IN_

#include "../../state.hpp"
#include "../../animation.hpp"

#include "../../drawing/draw_buffer.hpp"
#include "../../drawing/draw_ring.hpp"
#include "../../drawing/colours.hpp"

class TransitionRingInAnimation : public Animation {
    private:
        int ring_index = 9;

        ColourChannels fill_colour = BLACK;
    public:
        TransitionRingInAnimation() {
            ticks_per_frame = 10;
        }

        TransitionRingInAnimation(ColourChannels channels) {
            fill_colour = channels;
            ticks_per_frame = 10;
        }

        bool animate(struct State *state) override {
            ring_index--;

            if (ring_index < 0) {
                ring_index = 9;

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

#endif /* _TRANSITIONS_RING_IN_ */