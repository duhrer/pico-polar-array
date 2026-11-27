#ifndef _ANIMATION_H_
#define _ANIMATION_H_


#include "Adafruit_NeoPixel.hpp"

class Animation {
    public:
        int ticks_per_frame = 1;
        bool isEphemeral;

        // Animate the next cel, returns true if the animation needs to keep running.
        virtual bool animate(Adafruit_NeoPixel *neopixels) {
            return true;
        };

        // Should be called from animate
        virtual void draw(Adafruit_NeoPixel *neopixels) {};
};

struct AnimationNode {
    Animation* animation;
    AnimationNode* next;
};

class RollupOnceAnimation : public Animation {
    private:
        AnimationNode* active_animation_head;
    public:
        bool animate(Adafruit_NeoPixel *neopixels) {
            bool keepAnimationRunning = active_animation_head -> animation -> animate(neopixels);

            // Call draw before we reset the active animation, so that each
            // animation always gets a last chance to draw itself.
            draw(neopixels);

            if (keepAnimationRunning) {
                return keepAnimationRunning;
            }
            else {
                if (active_animation_head -> next) {
                    active_animation_head = active_animation_head->next;
                    return true;
                }
                else {
                    return false;
                }
            }
        }

        void draw(Adafruit_NeoPixel *neopixels) {
            active_animation_head -> animation -> draw(neopixels);
        }
};

class AnimationPlayer {
    private:
        int ticks;
        AnimationNode* active_animation_head;
        AnimationNode* finished_animation_head;
    public:
        // Returns true if we should keep going, false if we're done
        bool process_tick(Adafruit_NeoPixel* neopixels) {
            bool keepGoing = true;

            if (ticks % (active_animation_head->animation->ticks_per_frame) == 0) {
                bool keepGoing = active_animation_head->animation->animate(neopixels);

                if (!keepGoing) {
                    if (!active_animation_head->animation->isEphemeral) {
                        AnimationNode* finished_animation_node = new AnimationNode{active_animation_head->animation, nullptr};
                        // Store the animation for the next loop
                        if (finished_animation_head == nullptr) {
                            finished_animation_head = finished_animation_node;
                        }
                        // Stash repeating animations in order, i.e. each new
                        // entry goes at the end
                        else {
                            AnimationNode* tail_node = finished_animation_head;
                            while (tail_node->next != nullptr) {
                                tail_node = tail_node->next;
                            }
                            tail_node->next = finished_animation_node;
                        }
                    }

                    // Pick up the next animation if there is one
                    if (active_animation_head -> next != nullptr) {
                        active_animation_head = active_animation_head->next;
                        ticks = -1;
                    }
                    // No more animations
                    else {
                        if (finished_animation_head != nullptr) {
                            // Reset the stack of active animations.
                            active_animation_head = finished_animation_head;
                            finished_animation_head = nullptr;
                        }
                        else {
                            keepGoing = false;
                        }
                    }
                }
            }

            if (keepGoing) {
                ticks++;
            }

            return keepGoing;
        }

        // Add the new animation at the top of the stack.
        void addAnimationNode(AnimationNode* newAnimationNode) {
            if (active_animation_head != nullptr) {
                newAnimationNode -> next = active_animation_head;
            }

            active_animation_head = newAnimationNode;
        }
};

#endif /* _ANIMATION_H_ */