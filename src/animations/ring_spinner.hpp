#ifndef _ANIMATIONS_RING_SPINNER_
#define _ANIMATIONS_RING_SPINNER_

#include "../animation.hpp"
#include "../drawing/draw_ring.hpp"

class RingSpinAnimation : public Animation {
    private:
        int pixel_offsets[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        int cycles = 0;
    public:

        RingSpinAnimation(int ticks, bool ephemeral) : Animation (ticks, ephemeral) {           
        }

        RingSpinAnimation() : Animation(50, false) {
        }

        bool animate(Adafruit_NeoPixel *neopixels) override {
            cycles++;
            if (cycles >= 240) {
                neopixels->clear();
                neopixels->show();
                cycles = 0;
                return false;
            }
            else {
                for (int ring_index = 1; ring_index < 9; ring_index++) {
                    RingDef ring_def = ring_defs[ring_index];
                    int ring_length = (ring_def.end_index - ring_def.start_index) + 1;
                    int proportional_offset = ((100 * (cycles%60) / 59) * ring_length)/100;
                    pixel_offsets[ring_index] = proportional_offset;
                }

                draw(neopixels);
            }

            return true;
        };

        void draw(Adafruit_NeoPixel *neopixels)  override {
            // TODO: Make this more interesting and make it respond to
            // brightness controls
            uint32_t colour = neopixels->Color(0,0,128);

            neopixels->clear();

            // Ring 0 is constantly lit.
            setRingPixelColour(neopixels, colour, 0, 0);

            // Everything else moves
            for (int ring_index = 1; ring_index < 9; ring_index++) {
                int ring_pixel_index = pixel_offsets[ring_index];

                RingDef ring_def = ring_defs[ring_index];
                int ring_length = (ring_def.end_index - ring_def.start_index) + 1;

                int second_ring_pixel_index = (ring_pixel_index + (ring_length/2)) % ring_length;

                setRingPixelColour(neopixels, colour, ring_index, ring_pixel_index);    
                setRingPixelColour(neopixels, colour, ring_index, second_ring_pixel_index);                                
            }

            neopixels->show();
        };
};

#endif /* _ANIMATIONS_RING_SPINNER_ */