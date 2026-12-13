# Automatic Diffuser

An Arduino Uno prototype that releases two scents at set times while an episode plays. A 16x2 LCD shows the episode and a running timer.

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

This is a prototype. The schedule repeats every minute (5, 10 and 15 seconds), it is the same for all three episodes, and the timer is only corrected for one pause.

## License

MIT. See [LICENSE](LICENSE).
