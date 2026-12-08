#ifndef _ANIMATION_H_
#define _ANIMATION_H_

#include <list>

#include "state.hpp"

#include "Adafruit_NeoPixel.hpp"

class Animation {
    public:
        int ticks_per_frame = 1;
        bool isEphemeral = false;

        Animation() {
        }

        Animation(int ticks, bool ephemeral) {
            ticks_per_frame = ticks;
            isEphemeral = ephemeral;
        }

        // Animate the next cel, returns true if the animation needs to keep running.
        virtual bool animate(struct State* state) {
            return true;
        };

        // Must be called from animate to update buffer
        virtual void draw(struct State* state) {};
};

// If you want a single loop of simple animations, just use a player.  If you want to
// play multiple sub-animations once through, use a rollup.
class RollupOnceAnimation : public Animation {
    private:
        std::list<Animation *> active_animations;
        std::list<Animation *> completed_animations;
    public:
        bool animate(State *state) {
            Animation *current_animation = active_animations.front();
            bool keepAnimationRunning = current_animation -> animate(state);

            // Call draw before we reset the active animation, so that each
            // animation always gets a last chance to draw itself.
            draw(state);

            if (!keepAnimationRunning) {
                active_animations.pop_front();
                if (!current_animation->isEphemeral) {
                    completed_animations.push_back(current_animation);
                }

                if (active_animations.empty()) {
                    // We're done, reset ourselves for a future run
                    // std::list<Animation *>
                    // active_animations(completed_animations);
                    // completed_animations.erase(completed_animations.begin(), completed_animations.end());

                    active_animations = completed_animations;

                    std::list<Animation *> completed_animations;

                    keepAnimationRunning = false;
                }
                else {
                    keepAnimationRunning = true;
                }
            }

            return keepAnimationRunning;
        }

        void draw(State *state) {
            active_animations.front()->draw(state);
        }


        // Add the new animation at the top of the stack.
        void addAnimation(Animation* newAnimation) {
            active_animations.push_front(newAnimation);
        }
};

class AnimationPlayer {
    private:
        int ticks;

        std::list<Animation *> animations;
    public:
        // Returns true if we should keep going, false if we're done
        bool process_tick(struct State* state) {
            if (animations.size() == 0) {
                return false;
            }

            bool keepGoing = true;
            Animation *current_animation = animations.front();

            if ((ticks % current_animation->ticks_per_frame) == 0) {
                bool keepGoing = current_animation->animate(state);

                if (!keepGoing) {
                    animations.pop_front();
                   
                    if (!(current_animation->isEphemeral)) {
                        animations.push_back(current_animation);
                    }

                    // Crude reset so that the first frame always triggers for each
                    // new animation.
                    ticks = -1;
                }
            }

            if (keepGoing) {
                ticks++;
            }

            return keepGoing;
        }

        // Add the new animation at the top of the stack.
        void addAnimation(Animation* newAnimation) {
            animations.push_front(newAnimation);
        }
};

#endif /* _ANIMATION_H_ */
