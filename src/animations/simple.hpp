#ifndef _ANIMATIONS_SIMPLE_
#define _ANIMATIONS_SIMPLE_

#include "../animation.hpp"

class SimpleAnimation : public Animation {
    private:
        int pixel_index = -1;
    public:
        bool animate(Adafruit_NeoPixel *neopixels) override {
            pixel_index = pixel_index + 1;
            if (pixel_index < 241) {
                draw(neopixels);
                return true;
            }
            else {
                neopixels->clear();
                neopixels->show();
                pixel_index = -1;
                return false;
            }
        };

        void draw(Adafruit_NeoPixel *neopixels)  override {
            if (pixel_index == 0) {
                neopixels->clear();
            }
            neopixels->setPixelColor((uint16_t) 241 - pixel_index, neopixels->Color(25, 25, 25));
            neopixels->show();
        };
};

#endif /* _ANIMATIONS_SIMPLE_ */