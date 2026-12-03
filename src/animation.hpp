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

// TODO: Write a rollup example that uses lists.

// struct AnimationNode {
//     Animation* animation;
//     AnimationNode* next = nullptr;
// };

// // TODO: Make an example that uses this
// class RollupOnceAnimation : public Animation {
//     private:
//         AnimationNode* active_animation_head;
//     public:
//         bool animate(Adafruit_NeoPixel *neopixels) {
//             bool keepAnimationRunning = active_animation_head -> animation -> animate(neopixels);

//             // Call draw before we reset the active animation, so that each
//             // animation always gets a last chance to draw itself.
//             draw(neopixels);

//             if (keepAnimationRunning) {
//                 return keepAnimationRunning;
//             }
//             else {
//                 if (active_animation_head -> next) {
//                     active_animation_head = active_animation_head->next;
//                     return true;
//                 }
//                 else {
//                     return false;
//                 }
//             }
//         }

//         void draw(Adafruit_NeoPixel *neopixels) {
//             active_animation_head -> animation -> draw(neopixels);
//         }
// };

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
