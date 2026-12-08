#ifndef _DRAW_POLAR_H_
#define _DRAW_POLAR_H_

#include <math.h>

#include "colours.hpp"
#include "colour_mix_mode.hpp"
#include "../state.hpp"

// "Polar" layout, where positions are tracked in terms of the distance
// (radius) and direction (angle) relative to cell 18.
struct PolarCoords {
    double radius;
    double angle;
};

// Lookup table for polar coordinates for all pixels. Radius is the distance
// from the midpoint, which in our case is the number of rings from the centre.
const struct PolarCoords polar_coordinates[241] =
{
    // First (outer) ring, 60 pixels, 6 degrees apart
    { 8.0,   0 }, { 8.0,   6 }, { 8.0,  12 }, { 8.0,  18 },
    { 8.0,  24 }, { 8.0,  30 }, { 8.0,  36 }, { 8.0,  42 },
    { 8.0,  48 }, { 8.0,  54 }, { 8.0,  60 }, { 8.0,  66 },
    { 8.0,  72 }, { 8.0,  78 }, { 8.0,  84 }, { 8.0,  90 },
    { 8.0,  96 }, { 8.0, 102 }, { 8.0, 108 }, { 8.0, 114 },
    { 8.0, 120 }, { 8.0, 126 }, { 8.0, 132 }, { 8.0, 138 },
    { 8.0, 144 }, { 8.0, 150 }, { 8.0, 156 }, { 8.0, 162 },
    { 8.0, 168 }, { 8.0, 174 }, { 8.0, 180 }, { 8.0, 186 },
    { 8.0, 192 }, { 8.0, 198 }, { 8.0, 204 }, { 8.0, 210 },
    { 8.0, 216 }, { 8.0, 222 }, { 8.0, 228 }, { 8.0, 234 },
    { 8.0, 240 }, { 8.0, 246 }, { 8.0, 252 }, { 8.0, 258 },
    { 8.0, 264 }, { 8.0, 270 }, { 8.0, 276 }, { 8.0, 282 },
    { 8.0, 288 }, { 8.0, 294 }, { 8.0, 300 }, { 8.0, 306 },
    { 8.0, 312 }, { 8.0, 318 }, { 8.0, 324 }, { 8.0, 330 },
    { 8.0, 336 }, { 8.0, 342 }, { 8.0, 348 }, { 8.0, 354 },

    // Second ring, 48 pixels, 7.5 degrees apart
    { 7.0,   0 }, { 7.0,   7.5 }, { 7.0,  15 }, { 7.0,  22.5 },
    { 7.0,  30 }, { 7.0,  37.5 }, { 7.0,  45 }, { 7.0,  52.5 },
    { 7.0,  60 }, { 7.0,  67.5 }, { 7.0,  75 }, { 7.0,  82.5 },
    { 7.0,  90 }, { 7.0,  97.5 }, { 7.0, 105 }, { 7.0, 112.5 },
    { 7.0, 120 }, { 7.0, 127.5 }, { 7.0, 135 }, { 7.0, 142.5 },
    { 7.0, 150 }, { 7.0, 157.5 }, { 7.0, 165 }, { 7.0, 172.5 },
    { 7.0, 180 }, { 7.0, 187.5 }, { 7.0, 195 }, { 7.0, 202.5 },
    { 7.0, 210 }, { 7.0, 217.5 }, { 7.0, 225 }, { 7.0, 232.5 },
    { 7.0, 240 }, { 7.0, 247.5 }, { 7.0, 255 }, { 7.0, 262.5 },
    { 7.0, 270 }, { 7.0, 277.5 }, { 7.0, 285 }, { 7.0, 292.5 },
    { 7.0, 300 }, { 7.0, 307.5 }, { 7.0, 315 }, { 7.0, 322.5 },
    { 7.0, 330 }, { 7.0, 337.5 }, { 7.0, 345 }, { 7.0, 352.5 },

    // Third ring, 40 pixels, 9 degrees apart
    { 6.0,   0 }, { 6.0,   9 }, { 6.0,  18 }, { 6.0,  27 },
    { 6.0,  36 }, { 6.0,  45 }, { 6.0,  54 }, { 6.0,  63 },
    { 6.0,  72 }, { 6.0,  81 }, { 6.0,  90 }, { 6.0,  99 },
    { 6.0, 108 }, { 6.0, 117 }, { 6.0, 126 }, { 6.0, 135 },
    { 6.0, 144 }, { 6.0, 153 }, { 6.0, 162 }, { 6.0, 171 },
    { 6.0, 180 }, { 6.0, 189 }, { 6.0, 198 }, { 6.0, 207 },
    { 6.0, 216 }, { 6.0, 225 }, { 6.0, 234 }, { 6.0, 243 },
    { 6.0, 252 }, { 6.0, 261 }, { 6.0, 270 }, { 6.0, 279 },
    { 6.0, 288 }, { 6.0, 297 }, { 6.0, 306 }, { 6.0, 315 },
    { 6.0, 324 }, { 6.0, 333 }, { 6.0, 342 }, { 6.0, 351 },

    // Fourth ring, 32 pixels, 11.25 degrees apart
    { 5.0,   0 }, { 5.0,  11.25 }, { 5.0,  22.5 }, { 5.0,  33.75 },
    { 5.0,  45 }, { 5.0,  56.25 }, { 5.0,  67.5 }, { 5.0,  78.75 },
    { 5.0,  90 }, { 5.0, 101.25 }, { 5.0, 112.5 }, { 5.0, 123.75 },
    { 5.0, 135 }, { 5.0, 146.25 }, { 5.0, 157.5 }, { 5.0, 168.75 },
    { 5.0, 180 }, { 5.0, 191.25 }, { 5.0, 202.5 }, { 5.0, 213.75 },
    { 5.0, 225 }, { 5.0, 236.25 }, { 5.0, 247.5 }, { 5.0, 258.75 },
    { 5.0, 270 }, { 5.0, 281.25 }, { 5.0, 292.5 }, { 5.0, 303.75 },
    { 5.0, 315 }, { 5.0, 326.25 }, { 5.0, 337.5 }, { 5.0, 348.75 },

    // Fifth ring, 24 pixels, 15 degrees apart
    { 4.0,   0 }, { 4.0,  15 }, { 4.0,  30 }, { 4.0,  45 },
    { 4.0,  60 }, { 4.0,  75 }, { 4.0,  90 }, { 4.0, 105 },
    { 4.0, 120 }, { 4.0, 135 }, { 4.0, 150 }, { 4.0, 165 },
    { 4.0, 180 }, { 4.0, 195 }, { 4.0, 210 }, { 4.0, 225 },
    { 4.0, 240 }, { 4.0, 255 }, { 4.0, 270 }, { 4.0, 285 },
    { 4.0, 300 }, { 4.0, 315 }, { 4.0, 330 }, { 4.0, 345 },

    // Sixth ring,  16 pixels, 22.5 degrees apart
    { 3.0,   0 }, { 3.0,  22.5 }, { 3.0,  45 }, { 3.0,  67.5 },
    { 3.0,  90 }, { 3.0, 112.5 }, { 3.0, 135 }, { 3.0, 157.5 },
    { 3.0, 180 }, { 3.0, 202.5 }, { 3.0, 225 }, { 3.0, 247.5 },
    { 3.0, 270 }, { 3.0, 292.5 }, { 3.0, 315 }, { 3.0, 337.5 },

    // Seventh ring, 12 pixels, 30 degrees apart
    { 2.0,   0 }, { 2.0,  30 }, { 2.0,  60 }, { 2.0,  90 },
    { 2.0, 120 }, { 2.0, 150 }, { 2.0, 180 }, { 2.0, 210 },
    { 2.0, 240 }, { 2.0, 270 }, { 2.0, 300 }, { 2.0, 330 },

    // Eighth ring, 8 pixels, 45 degrees apart
    { 1.0,   0 }, { 1.0,  45 }, { 1.0,  90 }, { 1.0, 135 },
    { 1.0, 180 }, { 1.0, 225 }, { 1.0, 270 }, { 1.0, 315 },


    // Ninth ring, 1 pixel
    { 0.0, 0 }
};

// combine a standard set of coordinates relative to the centre of the unit with
// a second set of coordinates that orbits that point.
struct PolarCoords combinePolarCoordinates(struct PolarCoords *primary, struct PolarCoords *secondary) {

    // Combine them by converting to idealised cartesian coordinates.
    double primary_radians = primary -> angle * (M_PI / 180);
    double x1 = primary->radius * cos(primary_radians);
    double y1 = primary->radius * sin(primary_radians);

    double secondary_radians = secondary -> angle * (M_PI / 180);
    double x2 = secondary->radius * cos(secondary_radians);
    double y2 = secondary->radius * sin(secondary_radians);

    double xc = x1 + x2;
    double yc = y1 + y2;

    // The combined radius is the square root of the sums of square roots
    double combined_radius = sqrt((xc * xc) + (yc * yc));

    // The combined angle is the arctangent of the y value over the x value
    double combined_radians = atan2(yc, xc);
    double combined_angle = combined_radians * 180 / M_PI;

    struct PolarCoords combinedCoords = { combined_radius, combined_angle };
    return combinedCoords;
}

void fillPolarCircle(struct State *state, struct ColourChannels colourChannels, struct PolarCoords *coords, double fill_radius, ColourMixMode mode) {
    double radians = coords -> angle * (M_PI / 180);

    // Anything totally out of bounds we can just skip
    if (coords->radius - fill_radius <= 8) {
        for (int index = 0; index < TOTAL_NEOPIXELS; index++) {
            // Calculate the distance between two points described using polar
            // coordinates:
            // 
            // https://greenemath.com/Trigonometry/43/Polar-Equations-Graphs-IILesson.html
            PolarCoords cell_centre_coords = polar_coordinates[index];
            double cell_centre_radians = cell_centre_coords.angle * (M_PI / 180);

            float distance = sqrt(
                pow(coords->radius,2) + pow(cell_centre_coords.radius, 2)
                - (2 * cell_centre_coords.radius * coords->radius * cos(cell_centre_radians - radians))
            );

            // Here's the formula provided on this page:
            // https://raw.org/math/calculate-the-intersection-area-of-two-circles/
            //
            // d = the distance between the two centres (calculated above).
            // r1 = the radius of the pixel, i.e. 1.
            // r2 = the radius of the circle we're drawing i.e. fill_radius.
            //
            // Arr = r1 squared, i.e. 1
            // Brr = r2 squared.
            //
            // tA = 2 * acos((Arr + d * d - Brr) / (2 * d * r1))
            // tB = 2 * acos((Brr + d * d - Arr) / (2 * d * r2))
            //
            // Given all that, the area is:
            // 0.5 * (Arr * (tA - sin (tA)) + Brr * (tB - sin(tB))
            //
            // The area of the pixel is 1 * 1 * PI, so we divide the area by PI to
            // determine how much of the colour should be added to the pixel.

            // This page provides another formula which relies less on order of
            // operations (parentheses, melon farmer, do you use them?).
            // https://www.researchgate.net/figure/Area-of-overlapping-between-two-circles-of-different-sizes_fig3_275550769
            //
            // d = the distance between the two centres (calculated above).
            // r1 = the radius of the pixel, i.e. 1.
            // r2 = the radius of the circle we're drawing i.e. fill_radius.
            //
            // Arr = r1 squared, i.e. 1
            // Brr = r2 squared.
            //
            // area = (Arr * acos((d * d) + Arr - Brr / (2 * d * r1)) +
            //        (Brr * acos(((d * d) + Brr - Arr)/(2 * d * r2)) -
            //        (0.5 * sqrt((r1 + r2 -d)(d + r1 - r2)(d - r1 + r2)(d + r1 + r2)))

            // There's overlap if the distance is less than the sum of the two radii
            // (and the radii of the pixel is always 0.5).  If the distance is zero,
            // then there's perfect overlap and the pixel gets 100% of the region's
            // energy. Otherwise, we use the above formula to calculate how much
            // energy to contribute to this pixel.

            // Old algorithm for reference...
            // if (distance < (fill_radius + 0.5)) {
            if (distance < fill_radius) {
                int percentage_in_cell;
                // TODO: Use the full formula above if this isn't sufficiently good-looking.
                if (distance < (fill_radius / 2)) {
                    percentage_in_cell = 100;
                }
                else {
                    percentage_in_cell = 75;
                }

                struct ColourChannels scaledColourChannels = scaleColourChannels(colourChannels, percentage_in_cell);

                if (mode == MIX_COLOURS) {
                    struct ColourChannels mixedColourChannels = sumChannelColours(state->colour_channel_buffer[index], scaledColourChannels);

                    state->colour_channel_buffer[index] = mixedColourChannels;
                }
                else {
                    state->colour_channel_buffer[index] = scaledColourChannels;
                }
            }
        }
    }
}

void fillPolarCircle(struct State *state, struct ColourChannels colourChannels, struct PolarCoords *coords, double fill_radius) {
    fillPolarCircle(state, colourChannels, coords, fill_radius, MIX_COLOURS);
}

double standardise_angle(double angle) {
    while (angle < 0) {
        angle += 360;
    }

    while (angle > 360) {
        angle -= 360;
    }

    return angle;
}

void fillPolarWedge(struct State *state, struct ColourChannels channels, double start_angle, double end_angle, double start_radius, double end_radius, ColourMixMode mode) {
    start_angle = standardise_angle(start_angle);
    end_angle = standardise_angle(end_angle);

    for (int index = 0; index < TOTAL_NEOPIXELS; index++) {
        PolarCoords pixel_coords = polar_coordinates[index];

        // Needs to support wrapping, i.e. if the start angle is greater than
        // the end angle. Our test code used a 30 degree wedge, so we'd end up
        // with values like 0,30 180,210, 330,0, 345,15
        bool pixel_is_in_wedge = false;

        if (pixel_coords.radius >= start_radius && pixel_coords.radius <= end_radius) {
            // The centre pixel is a special case, i.e. it exists at all angles.
            if (pixel_coords.radius == 0) {
                pixel_is_in_wedge = true;
            }

            // ex: 30, 60
            else if (start_angle < end_angle) {
                if (pixel_coords.angle >= start_angle && pixel_coords.angle <= end_angle) {
                    pixel_is_in_wedge = true;
                }
            }
            // ex: 345, 15
            else {
                if (pixel_coords.angle >= start_angle || pixel_coords.angle <= end_angle) {
                    pixel_is_in_wedge = true;
                }
            }
        }

        if (pixel_is_in_wedge) {
            if (mode == MIX_COLOURS) {
                struct ColourChannels mixedColourChannels = sumChannelColours(state->colour_channel_buffer[index], channels);
                state->colour_channel_buffer[index] = mixedColourChannels;
            }
            else {
                state->colour_channel_buffer[index] = channels;
            }
        }
    }
}

void fillPolarWedge(struct State *state, struct ColourChannels channels, double start_angle, double end_angle) {
    fillPolarWedge(state, channels, start_angle, end_angle, 0.0, 8.0, MIX_COLOURS);
}

void fillPolarWedge(struct State *state, struct ColourChannels channels, double start_angle, double end_angle, double start_radius, double end_radius) {
    fillPolarWedge(state, channels, start_angle, end_angle, start_radius, end_radius, MIX_COLOURS);
}

void fillPolarWedge(struct State *state, struct ColourChannels channels, double start_angle, double end_angle, ColourMixMode mode) {
    fillPolarWedge(state, channels, start_angle, end_angle, 0, 9, mode);
}



void fillPolarArc(struct State *state, struct ColourChannels channels, double start_angle, double end_angle, double radius, ColourMixMode mode){
    start_angle = standardise_angle(start_angle);
    end_angle = standardise_angle(end_angle);

    for (int index = 0; index < TOTAL_NEOPIXELS; index++) {
        PolarCoords pixel_coords = polar_coordinates[index];

        if (pixel_coords.radius == radius) {
            // Needs to support wrapping, i.e. if the start angle is greater than
            // the end angle. Our test code used a 30 degree wedge, so we'd end up
            // with values like 0,30 180,210, 330,0, 345,15
            bool pixel_is_in_wedge = false;

            // The centre pixel is a special case, i.e. it exists at all angles.
            if (pixel_coords.radius == 0) {
                pixel_is_in_wedge = true;
            }

            // ex: 30, 60
            else if (start_angle < end_angle) {
                if (pixel_coords.angle >= start_angle && pixel_coords.angle <= end_angle) {
                    pixel_is_in_wedge = true;
                }
            }
            // ex: 345, 15
            else {
                if (pixel_coords.angle >= start_angle || pixel_coords.angle <= end_angle) {
                    pixel_is_in_wedge = true;
                }
            }


            if (pixel_is_in_wedge) {
                if (mode == MIX_COLOURS) {
                    struct ColourChannels mixedColourChannels = sumChannelColours(state->colour_channel_buffer[index], channels);
                    state->colour_channel_buffer[index] = mixedColourChannels;
                }
                else {
                    state->colour_channel_buffer[index] = channels;
                }
            }
        }
    }
}

void fillPolarArc(struct State *state, struct ColourChannels channels, double start_angle, double end_angle, double radius) {
    fillPolarArc(state, channels, start_angle, end_angle, radius, MIX_COLOURS);
}

#endif /* _DRAW_POLAR_H_ */
