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
#include "animations/rainbow_polar_distorted.hpp"

#include "animations/polar_flower.hpp"

#include "animations/pac_man.hpp"

#include "animations/eye/eye-rollup.hpp"

#include "animations/transitions/transition-wipe.hpp"
#include "animations/transitions/transition-ring-out.hpp"
#include "animations/transitions/transition-ring-in.hpp"
#include "animations/transitions/transition-pause.hpp"
#include "animations/transitions/transition-polar-mix-out.hpp"

#include "animations/effects/effects-wormhole.hpp"
#include "animations/effects/effects-reverse-wormhole.hpp"

// Copied from pico-examples
#include "nec_receive_library/nec_receive.c"

struct State state = {
    .keep_running = true,
    .is_lit = true,
    .max_brightness = 50,
    .ms_between_ticks = 20, // Max 50 FPS

    .mono_colour_channels = { 0, 0, 255 },

    .colour_channel_buffer = { { 0, 0, 0 } }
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
    TransitionRingInAnimation transition_ring_in_animation = TransitionRingInAnimation();
    TransitionPause transition_one_second_pause = TransitionPause(1000);
    TransitionPolarMixOutAnimation transition_polar_mix_to_black = TransitionPolarMixOutAnimation();

    // Effects use to distort the final results of the previous animation
    EffectsWormholeAnimation effects_wormhole_animation = EffectsWormholeAnimation();
    EffectsReverseWormholeAnimation effects_reverse_wormhole_animation = EffectsReverseWormholeAnimation();

    RingSpinnerAnimation ring_spin_animation = RingSpinnerAnimation(5, false);

    PolarOscillatorAnimation polar_oscillator_animation = PolarOscillatorAnimation();

    RainbowPolarDistortedAnimation rainbow_polar_oscillator_animation = RainbowPolarDistortedAnimation();

    PolarFlowerAnimation polar_flower_animation = PolarFlowerAnimation();

    PacManAnimation pac_man_animation = PacManAnimation();

    RainbowPolarDistortedAnimation rainbow_polar_distorted_animation = RainbowPolarDistortedAnimation();

    EyeRollupAnimation eye_rollup_animation = EyeRollupAnimation();

    AnimationPlayer player = AnimationPlayer();

    player.addAnimation(&transition_ring_out_animation);
    player.addAnimation(&polar_oscillator_animation);

    player.addAnimation(&transition_ring_in_animation);
    player.addAnimation(&pac_man_animation);

    player.addAnimation(&transition_ring_out_animation);
    player.addAnimation(&transition_one_second_pause);
    player.addAnimation(&effects_wormhole_animation);
    player.addAnimation(&rainbow_polar_oscillator_animation);

    player.addAnimation(&transition_wipe_animation);
    player.addAnimation(&polar_flower_animation);

    player.addAnimation(&transition_ring_in_animation);
    player.addAnimation(&transition_one_second_pause);

    player.addAnimation(&effects_reverse_wormhole_animation);
    player.addAnimation(&rainbow_polar_distorted_animation);

    player.addAnimation(&transition_polar_mix_to_black);
    player.addAnimation(&ring_spin_animation);


    // Startup animation
    player.addAnimation(&eye_rollup_animation);

    while (state.keep_running) {
        // Check for any IR inputs

        /*

        TODO: Fix and test IR support, including:

        1. On (triggers on animation)
        2. Off (triggers off animation)
        3. Brightness Up
        4. Brightness Down
        5. Speed Increase?
        6. Solid colour, perhaps hit it again to pulse in, out
        7. Continuous colour cycling, hit again for other modes
        8. Discrete colour cycling, hit again for other modes, such as wiping

        */

        // If this is enabled, there are eventual hangs.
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

