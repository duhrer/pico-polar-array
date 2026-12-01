#ifndef _ANIMATIONS_EPHEMERAL_
#define _ANIMATIONS_EPHEMERAL_

#include "../animation.hpp"

class EphemeralAnimation : public Animation {
    private:
        int pixel_index = -1;
    public:
        EphemeralAnimation() : Animation(1,true) {
        }

        bool animate(Adafruit_NeoPixel *neopixels) override {
            pixel_index = pixel_index + 1;
            if (pixel_index < 241) {
                draw(neopixels);
                return true;
            }
            else {
                pixel_index = -1;
                return false;
            }
        };

        void draw(Adafruit_NeoPixel *neopixels)  override {
            if (pixel_index == 0) {
                neopixels->clear();
            }
            neopixels->setPixelColor((uint16_t)pixel_index, neopixels->Color(50, 0, 0));
            neopixels->show();
        };
};

#endif /* _ANIMATIONS_EPHEMERAL_ */