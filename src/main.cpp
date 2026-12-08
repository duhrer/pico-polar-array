#include <stdio.h>

#include "Adafruit_NeoPixel.hpp"

#include "state.hpp"
#include "infrared.hpp"

#include "drawing/colours.hpp"
#include "drawing/draw_buffer.hpp"

#include "animation.hpp"

#include "animations/ring_spinner.hpp"

#include "animations/polar_oscillator.hpp"
#include "animations/rainbow_polar_oscillator.hpp"
#include "animations/polar_flower.hpp"

#include "animations/pac_man.hpp"

#include "animations/eye/eye-rollup.hpp"

#include "animations/transitions/transition-wipe.hpp"
#include "animations/transitions/transition-ring-out.hpp"
#include "animations/transitions/transition-ring-in.hpp"

#include "animations/effects/effects-wormhole.hpp"

// Copied from pico-examples
#include "nec_receive_library/nec_receive.c"

/*

    TODO: Implement Rollups

    TODO: Make transition animations like wipes that don't clear the buffer

    TODO: Make an effects animation that copies the buffer and then rotates it
    over time


*/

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

/*

    Animation manager should have a linked list representing the sub-segments.

    Rollup animations could seamlessly deliver their "children" one frame at a
    time to the manager, so the manager is always just like "next frame".

*/


struct State state = {
    .keep_running = true,
    .is_lit = true,
    .max_brightness = 50,
    .ms_between_ticks = 20, // Max 50 FPS

    .mono_colour_channels = { 0, 0, 255 }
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

    // Transitions reused between various animations...
    TransitionWipeAnimation transition_wipe_animation = TransitionWipeAnimation();
    TransitionRingOutAnimation transition_ring_out_animation = TransitionRingOutAnimation();
    TransitionRingInAnimation transion_ring_in_animation = TransitionRingInAnimation();

    // Effects use to distort the final results of the previous animation
    EffectsWormholeAnimation effects_wormhole_animation = EffectsWormholeAnimation();

    RingSpinnerAnimation ring_spin_animation = RingSpinnerAnimation(5, false);

    PolarOscillatorAnimation polar_oscillator_animation = PolarOscillatorAnimation();

    RainbowPolarOscillatorAnimation rainbow_polar_oscillator_animation = RainbowPolarOscillatorAnimation();

    PolarFlowerAnimation polar_flower_animation = PolarFlowerAnimation();

    PacManAnimation pac_man_animation = PacManAnimation();

    EyeRollupAnimation eye_rollup_animation = EyeRollupAnimation();

    AnimationPlayer player = AnimationPlayer();

    player.addAnimation(&transition_wipe_animation);

    player.addAnimation(&ring_spin_animation);

    player.addAnimation(&transition_ring_out_animation);

    player.addAnimation(&polar_oscillator_animation);

    player.addAnimation(&transion_ring_in_animation);

    player.addAnimation(&pac_man_animation);

    player.addAnimation(&transition_ring_out_animation);

    player.addAnimation(&effects_wormhole_animation);

    player.addAnimation(&rainbow_polar_oscillator_animation);

    player.addAnimation(&transition_wipe_animation);

    player.addAnimation(&polar_flower_animation);

    // Startup animation
    player.addAnimation(&eye_rollup_animation);

    while (state.keep_running) {
        // Check for any IR inputs

        // If this is enable, there are eventual hangs.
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

