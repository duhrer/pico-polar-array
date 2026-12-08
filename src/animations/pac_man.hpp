#ifndef _ANIMATIONS_PAC_MAN_
#define _ANIMATIONS_PAC_MAN_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"

#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_polar.hpp"
#include "../drawing/colours.hpp"

class PacManAnimation : public Animation {
    private:
        struct PolarCoords dotCoords[2] = { {7.0, 0}, {10.0, 0} };

        int cycles = 0;

        int direction = 1;
        
        int angle_delta = 10;

        int mouth_angle = 50;
        int max_mouth_angle = 90;
        int min_math_angle = 10;

    public:
        bool animate(struct State *state) override {
            cycles++;

            if (cycles >= 240) {
                clear_buffer(state);
                cycles = 0;
                mouth_angle = 50;
                return false;
            }
            else {
                int new_math_angle = mouth_angle + (direction * angle_delta);

                if (new_math_angle <= max_mouth_angle && new_math_angle >= min_math_angle) {
                    mouth_angle = new_math_angle;
                }
                else {
                    direction *= -1;
                }

                draw(state);
            }

            return true;
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            double start_angle = (mouth_angle/2);
            double end_angle = 360 - (mouth_angle/2);

            // Draw dots 
            for (int index = 0; index < 2; index++) {
                struct PolarCoords singleDot = { dotCoords[index].radius - ((cycles/6) % 3), dotCoords[index].angle};
                fillPolarCircle(state, WHITE, &singleDot, 0.5);
            }

            fillPolarWedge(state, YELLOW, start_angle, end_angle, REPLACE_COLOURS);
        };
};

#endif /* _ANIMATIONS_PAC_MAN_ */