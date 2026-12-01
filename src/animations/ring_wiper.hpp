#ifndef _ANIMATIONS_RING_WIPER_
#define _ANIMATIONS_RING_WIPER_

#include "../animation.hpp"
#include "../drawing/draw_ring.hpp"

class RingWiperAnimation : public Animation {
    private:
        int cycles = 0;
    public:

        RingWiperAnimation(int ticks, bool ephemeral) : Animation (ticks, ephemeral) {            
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
                draw(neopixels);
            }

            return true;
        };

        void draw(Adafruit_NeoPixel *neopixels)  override {
            if ((cycles % 60) == 0) {
                neopixels -> clear();
            }

            // TODO: Make this more interesting and make it respond to
            // brightness controls
            uint32_t colour = neopixels->Color(0,128,0);

            neopixels->clear();

            // Ring 0 is constantly lit.
            setRingPixelColour(neopixels, colour, 0, 0);

            // Everything else expands
            for (int ring_index = 1; ring_index < 9; ring_index++) {
                RingDef ring_def = ring_defs[ring_index];
                int ring_length = (ring_def.end_index - ring_def.start_index) + 1;

                int pixels_to_light = ((100 * (cycles%61)/60) * ring_length)/100;

                fillRingSection(neopixels, colour, ring_index, 0, pixels_to_light);
            }

            neopixels->show();
        };
};

#endif /* _ANIMATIONS_RING_WIPER_ */