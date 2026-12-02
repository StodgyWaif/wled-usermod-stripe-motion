# WLED Stripe Motion usermod

`Stripe Motion` draws animated parallel stripes over a solid background on WLED 2D segments.

## Controls

| WLED control | Purpose |
| --- | --- |
| Speed | Travel speed |
| Stripe Width | Foreground duty cycle, from about 2% to 98% of each stripe cell |
| Stripe Count | 1 to 24 stripes across the projected canvas |
| Angle | Center is vertical; left is negative angle; right is positive angle |
| Reverse | Reverses travel direction |
| Background | Color 1 |
| Stripe | Color 2 |

At the centered Angle position (`128`), stripes are exactly vertical. Moving left rotates toward approximately -90 degrees; moving right rotates toward approximately +90 degrees.

Stripe Width and Stripe Count are independent. For example, 8 stripes at a 25% width produces narrow foreground stripes and a background approximately three times wider. A 75% width reverses that relationship.

## Build

The included GitHub Actions workflow builds current upstream WLED for the generic 4 MB ESP32 `esp32dev` target and publishes an OTA firmware artifact. Back up WLED configuration, presets, and LED maps before flashing custom firmware.
