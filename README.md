# Automatic Diffuser

A prototype that sprays a matching scent during each act of a movie, so the audience can smell the story as well as see and hear it.

## The idea

The plan was to combine this device with research from a perfume company, which would produce the scent for each act. The final version would run for several hours, the full length of a movie, and release each scent at the right moment.

## What this prototype does

This is the first step: an Arduino Uno that releases two scents at set times while an episode plays. A 16x2 LCD shows the episode and a running timer, and buttons change the episode or pause it.

## Pins

| Part | Pin |
|---|---|
| Scent 1 output | 5 |
| Scent 2 output | 7 |
| Previous button | 2 |
| Pause button | 3 |
| Next button | 9 |
| LCD (I2C, address 0x27) | A4, A5 |

Drive the scent outputs through a transistor or relay, not straight from the pins. The buttons use `INPUT_PULLUP` and the sketch reacts when a pin goes HIGH, so they need normally-closed buttons wired to GND.

Library: **LiquidCrystal I2C** by Frank de Brabander.

## Known limits

The test schedule repeats every minute (at 5, 10 and 15 seconds) and is the same for all three episodes. The timer is only corrected for one pause. A full movie would need its own schedule and a timer that stays correct for hours.

## Status

I cleaned up the code for this repo. This version compiles, but it has not been tested on the real hardware since then.

## License

MIT. See [LICENSE](LICENSE).
