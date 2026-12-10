#ifndef _TRANSITIONS_PAUSE_
#define _TRANSITIONS_PAUSE_

#include "../../state.hpp"
#include "../../animation.hpp"

class TransitionPause : public Animation {
    private:
        int ticks = 0;
        int ms_to_pause = 1000;

        public:
        TransitionPause(int ms) {
            ms_to_pause = ms;
        }


        bool animate(struct State *state) override {
            ticks++;

            if ((ticks * state->ms_between_ticks) > ms_to_pause) {
                ticks = 0;
                return false;
            }

            return true;
        };

        void draw(struct State *state)  override {
        };
};

#endif /* _TRANSITIONS_PAUSE_ */