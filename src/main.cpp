#include <stdio.h>

#include "Adafruit_NeoPixel.hpp"

#include "state.hpp"
#include "infrared.hpp"

#include "drawing/colours.hpp"
#include "drawing/draw_buffer.hpp"

#include "animation.hpp"
#include "animations/simple.hpp"
#include "animations/ephemeral.hpp"
#include "animations/ring_spinner.hpp"
#include "animations/ring_wiper.hpp"

// Copied from pico-examples
#include "nec_receive_library/nec_receive.c"

#ifndef IR_RX_GPIO_PIN
#define IR_RX_GPIO_PIN 5
#endif

/*

    TODO: IR support, including:

    1. On (triggers on animation)
    2. Off (triggers off animation)
    3. Brightness Up
    4. Brightness Down
    5. Speed Increase?
    6. Solid colour, perhaps hit it again to pulse in, out
    7. Continuous colour cycling, hit again for other modes
    8. Discrete colour cycling, hit again for other modes, such as wiping
    
*/

// TODO: WS2812 support

// TODO: implement new "tick" animation support including chained animations
/*

    Animation manager should have a linked list representing the sub-segments.

    Rollup animations could seamlessly deliver their "children" one frame at a
    time to the manager, so the manager is always just like "next frame".

*/


// TODO: Delay initial startup to make it easier to put the unit in bootsel mode
// before it tries to power the lights.

// TODO: startup animation should be an eye opening and looking around, then closing.

// TODO: adapt work from hex unit, including polar coordinates for all lights

// TODO: Pass state to animations so they can respect the brightness and other
// common state variables.

struct State state = {
    .keep_running = true,
    .is_lit = true,
    .max_brightness = 50,
    .ms_between_ticks = 20, // Max 50 FPS

    .mono_colour_channels = { 255, 0, 0}
};


Adafruit_NeoPixel neopixels = Adafruit_NeoPixel(TOTAL_NEOPIXELS, NEOPIXELS_PIN, NEO_GRB + NEO_KHZ800);
PIO pio = pio0;
int rx_sm;

void setup() {
    // Initialise lights
    neopixels.begin();
    neopixels.clear();
    neopixels.show();

    stdio_init_all();

    rx_sm = nec_rx_init(pio, IR_RX_GPIO_PIN);
}


int main() {
    // Delay on power on/reset to give time to put the unit into bootloader mode.
    sleep_ms(1000);

    setup();

    // TODO: Add startup animation to rollup

    SimpleAnimation simple_animation = SimpleAnimation();
    RingSpinAnimation ring_spin_animation = RingSpinAnimation(5, false);

    RingWiperAnimation ring_wiper_animation = RingWiperAnimation(2, false);


    EphemeralAnimation ephemeral_animation = EphemeralAnimation();

    AnimationPlayer player = AnimationPlayer();

    player.addAnimation(&simple_animation);
    player.addAnimation(&ring_spin_animation);
    player.addAnimation(&ring_wiper_animation);
    player.addAnimation(&ephemeral_animation);


    while (state.keep_running) {
        // Check for any IR inputs
        // respond_to_ir_input(pio, rx_sm, &state);


        if (state.is_lit) {
            // Update the current animation let it draw to the state's buffer.
            // If the player returns false, we're done.
            state.keep_running = player.process_tick(&state);

            draw_buffer(&state, &neopixels);            
        }

        sleep_ms(state.ms_between_ticks);
    }

    neopixels.clear();
    neopixels.show();
}

