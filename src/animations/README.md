# Animations and Drawing

## Drawing

All of the animations in this project are "drawn" on an array of Neopixels.
Thus, all the drawing functions ultimately operate against a Neopixel object.

Drawing could be expressed in terms of the raw fill, in terms of rings, and in
terms of polar coordinates.

May want to have three styles of drawing.  The first just exposes the underlying
fill methods, for things like clearing the lights or displaying a solid colour.
In the second, we update individual pixels without regard for their previous
state, such as drawing a new colour over the existing colour in a "wipe".  In
the final mode, where there are complex issues like colour mixing, we update our
own array of colour values and then write that to the pixel array. 

Figure out how to handle brightness and whether we can still use the neopixel
colour functions.

## Animation

An animation is either a single sequence or a "roll up" of multiple sequences.
It is meant to be operated by a "player" (see below), and its only
responsibility is to animate and draw a single frame, and then report whether
the animation is finished. It has a variable to indicate how many "ticks" it
should wait before triggering.


## Animation Player

Unlike previous projects, as we're only driving one array, we do not need
parallel animations or multiple timers.  We can just have a single tick-based
mechanism, i.e the player checks to see if a frame should be generated, asks the
animation to generate one if needed, and then sleeps for a "tick". The actual
length of the tick in milliseconds is configurable using an IR remote.

## Animations

Static Color Modes:

1. Just display a solid colour.
2. Oscillate the overall brightness for all pixels.
3. Oscillate the brightness for two or more bands, like the existing double
   rainbow.

Discrete rainbow modes:

1. Wipe with a new colour like the hands of a clock (polar coordinates, varying
   the angle)
2. Wipe with a new colour from the innermost ring to the outermost (polar
   coordinates, varying the distance from the centre)
3. Wipe with a new colour from the outermost rin to the innermost
4. Sine waves of colour like the demo in the hex-unit work
5. A rollup that cycles through all modes in the same order each time.
5. A rollup that cycles through all modes in random order

Continuous rainbow mode should simulate bodies of energy moving through the
space in terms of polar coordinates. If you have a centre of gravity that orbits
the centre of the unit, and have a ball orbiting that, the ball will weave in
and out as it moves around. This is similar to what we did with the plasma
aurora.

Polar eye animations should be preserved/extended from the hex-unit work and
used as a "startup" animation.  At the end of the animation, centre the pupil
and expand that to fill the unit with black.
