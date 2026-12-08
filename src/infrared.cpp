#include "state.hpp"

// Copied from pico-examples
#include "nec_receive_library/nec_receive.h"
/*

    Codes used by 'practical series ii' remote:

    00:45 - On button (at last used brightness)
    00:46 - White + Dimmed brightness
    00:47 - Off button
    00:44 - 'Stepped' colour cycling
    00:40 - Turn on timer?
    00:43 - Add one hour to timer
    00:07 - Continuous transitions between colours
    00:15 - Increase brightness
    00:09 - Decrease brightness
    00:16 - Red
    00:19 - Green
    00:0d - Blue
    00:0c - Orange
    00:18 - Light Green
    00:5e - Light Blue
    00:08 - Blueish Purple
    00:1c - Light Orange
    00:5a - Lightest Blue
    00:42 - Reddish Purple
    00:52 - Yellow
    00:4a - White + Full Brightness

    Codes used by kit's 'number pad' remote:

    00:45 - 1
    00:46 - 2
    00:47 - 3
    00:44 - 4
    00:40 - 5
    00:43 - 6
    00:07 - 7
    00:15 - 8
    00:09 - 9
    00:16 - *
    00:19 - 0
    00:0d - #
    00:0c - (not present)
    00:18 - Up Arrow
    00:5e - (not present)
    00:08 - Left Arrow
    00:1c - OK
    00:5a - Right Arrow
    00:42 - (not present)
    00:52 - Down Arrow
    00:4a - (not present)

    The LED light curtains I've used recently come with a larger controller that
    uses a different 32 bit payload. The NEC standard should be 32 bits, as in:

    uint8_t address;
    uint8_t inverted_address;
    uint8_t data;
    uint8_t inverted_data;

    The light curtain remote uses the first byte for the data, the second byte
    for its inverse, and something weird for the third and fourth byte that
    causes the NEC decode function to return `false`.  We detect this and set
    the data we care about based on the first byte of the remote's payload,
    which is:

    DA - Off
    D2 - Return to subtitle
    D9 - On
    F4 - Discrete Rainbow
    F5 - Continuous Rainbow
    F0 - Dynamic Gallery
    A4 - increase brightness
    A3 - Horizontal Flip
    91 - decrease brightness
    F9 - Increase speed
    F7 - Up Arrow
    A5 - Decrease speed
    F6 - Left Arrow
    75 - home/enter? (mountain with sun/moon)
    EF - Right Arrow
    E3 - Static Gallery Pause
    D6 - Down Arrow
    AC - Static Gallery Flicker
    F3 - Music Mode 1
    E5 - Music Mode 2
    E0 - Music Mode 3
    FE - 1 Hour Timer
    FF - 2 Hour Timer
    FD - 3 Hour Timer

    Thankfully there is no overlap in the codes used between the two.

*/

void respond_to_ir_input(PIO pio, int rx_sm, struct State* state) {
    uint8_t last_data;

    while (!pio_sm_is_rx_fifo_empty(pio, rx_sm)) {
        uint8_t rx_address, rx_data;
        uint32_t rx_frame = pio_sm_get(pio, rx_sm);

        bool isProperNEC = nec_decode_frame(rx_frame, &rx_address, &rx_data);

        // Workaround to enable support for second non-NEC remote.
        uint8_t data = isProperNEC ? rx_data : (rx_frame >> 24) & 0xFF;

        if (data == last_data) {
            continue;
        }

        last_data = data;      

        switch(data) {
            // On Button
            case 0x45:
            case 0xD9:
                // TODO: Trigger "wake up" animation by adding ephemeral startup
                // animation and setting the current animation to follow it.
                state->is_lit = true;
                break;

            // Off Button
            case 0x44:
            case 0xF4:
                state->is_lit = false;
                break;

            // Increase Brightness
            case 0x15:
            case 0xA4:
                increase_brightness(state);
                break;

            // Decrease Brightness
            case 0x09:
            case 0x91:
                decrease_brightness(state);
                break;

            // Increase Speed
            case 0xF9:
                increase_speed(state);
                break;

            // Decrease Speed
            case 0xA5:
                decrease_speed(state);
                break;

            // TODO: Discrete Rainbow mode(s)
            // TODO: Continuous Rainbow mode(s)

            // Colour controls
            case 0x16: // Red
                state->mono_colour_channels = RED;
                break;

            case 0x19: // Green
                state->mono_colour_channels = GREEN;
                break;

            case 0x0d: // Blue
                state->mono_colour_channels = BLUE;
                break;

            case 0x0c: // Orange
                state->mono_colour_channels = ORANGE;

            case 0x08: // Indigo
                state->mono_colour_channels = INDIGO;
                break;

            case 0x42: // Violet
                state->mono_colour_channels = VIOLET;
                break;

            case 0x52: // Yellow
                state->mono_colour_channels = YELLOW;
                break;

            case 0x4a: // White + Full Brightness
                state->mono_colour_channels = WHITE;
                state->max_brightness = MAX_BRIGHTNESS;
                break;

            case 0x46: // White + Dimmed brightness
                state->mono_colour_channels = WHITE;
                state->max_brightness = DIM_BRIGHTNESS;
                break;

            case 0x18: // Light Green
                state->mono_colour_channels = LIGHT_GREEN;
                break;

            case 0x5e: // Light Blue
                state->mono_colour_channels = LIGHT_BLUE;
                break;

            case 0x5a: // Lightest Blue
                state->mono_colour_channels = LIGHTEST_BLUE;
                break;

            case 0x1c: // Light Orange
                state->mono_colour_channels = LIGHT_ORANGE;
                break;
        }
    }
}