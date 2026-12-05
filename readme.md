# WLED Stripe Motion

Stripe Motion is a custom animated stripe effect for WLED 2D segments. It draws parallel foreground stripes over a solid background and provides controls for stripe width, stripe count, angle, movement speed, and direction.

The center of the Angle slider produces vertical stripes. Moving the slider left applies a negative angle, and moving it right applies a positive angle.

## Features

- Animated parallel stripes for WLED 2D segments
- Adjustable movement speed
- Adjustable foreground stripe width
- Adjustable number of stripes
- Signed angle control centered on vertical
- Reverse movement option
- Independent solid background and stripe colors
- A basic 1D fallback mode
- GitHub Actions workflow for compiling an ESP32 OTA firmware image

## Controls

| WLED control | Purpose |
| --- | --- |
| Speed | Controls stripe travel speed |
| Stripe Width | Sets the percentage of each repeating stripe cell occupied by the foreground stripe color |
| Stripe Count | Sets approximately 1 to 24 stripes across the projected canvas |
| Angle | Center is vertical; left applies a negative angle; right applies a positive angle |
| Reverse | Reverses the direction of stripe travel |
| Background | WLED Color 1 |
| Stripe | WLED Color 2 |

### Stripe width examples

Stripe Width and Stripe Count are independent.

- At approximately 25% Stripe Width, the foreground stripe occupies about one-quarter of each repeating cell and the background occupies about three-quarters.
- At approximately 50%, the foreground and background are approximately equal in width.
- At approximately 75%, the foreground stripe occupies about three-quarters of each repeating cell.

The implemented width range is approximately 2% to 98%, so both colors remain visible at the slider extremes.

### Angle behavior

| Slider position | Approximate result |
| --- | --- |
| 0% | -90 degrees |
| 25% | -45 degrees |
| 50% | Vertical, 0 degrees |
| 75% | +45 degrees |
| 100% | +90 degrees |

The exact centered WLED slider value is 128.

## Requirements

- WLED with usermod support
- An ESP32-class controller is recommended
- A configured WLED 2D matrix or 2D segment
- PlatformIO when compiling locally

Stripe Motion is primarily intended for 2D use. A 1D segment displays moving bands, but the Angle control has no meaningful visual effect in 1D mode.

## Tested configuration

Stripe Motion v0.2.0 has been tested with:

- WLED 17.0.0-dev
- Original ESP32, processor ESP32-D0WD-V3
- 4 MB flash
- 800 physical LEDs
- WLED 2D mapping with 4,840 logical positions
- A SparkleMap-generated LED map

Other ESP32 variants and installation sizes may work, but they have not yet been hardware-tested by the project author. ESP8266 is not currently listed as supported.

## Installation from source

The recommended installation method is to compile the usermod with WLED from reviewed source.

Clone this repository alongside a WLED checkout:

```text
projects/
  WLED/
  wled-usermod-stripe-motion/
```

Add a local reference to `WLED/platformio_override.ini`. Replace the environment with the one appropriate for the target controller:

```ini
[env:esp32dev_stripe_motion]
extends = env:esp32dev
custom_usermods =
  ${env:esp32dev.custom_usermods}
  symlink://C:/path/to/projects/wled-usermod-stripe-motion
```

Windows paths in a `symlink://` reference should use forward slashes.

Build and upload the `esp32dev_stripe_motion` environment using PlatformIO.

The repository can also be referenced directly from GitHub:

```ini
custom_usermods =
  ${env:esp32dev.custom_usermods}
  https://github.com/StodgyWaif/wled-usermod-stripe-motion.git#v0.2.0
```

## Building with GitHub Actions

The included workflow compiles WLED with Stripe Motion for the generic 4 MB `esp32dev` target and publishes a downloadable artifact.

A successful workflow artifact contains:

```text
WLED_ESP32_Stripe_Motion_OTA.bin
BUILD-INFO.txt
SHA256SUMS.txt
stripe-motion-library.json
```

`WLED_ESP32_Stripe_Motion_OTA.bin` is intended for a normal OTA update through the WLED web interface on compatible original ESP32 hardware.

The generic `esp32dev` image is not intended for ESP32-C3, ESP32-S2, ESP32-S3, ESP8266, or controllers requiring a specialized WLED build environment.

## Installing an OTA firmware image

Before installing custom firmware, back up:

- WLED configuration
- WLED presets
- LED map files such as `ledmap.json`
- Any usermod-specific settings

Then:

1. Open the WLED web interface.
2. Go to **Config > Security & Updates**.
3. Find **Manual OTA Update**.
4. Select `WLED_ESP32_Stripe_Motion_OTA.bin`.
5. Start the update.
6. Do not disconnect power or network access during the upload and restart.
7. After WLED restarts, confirm the LED configuration, 2D map, usermod settings, and presets before operating at high brightness.

Only install a precompiled image when its target matches the controller. Building from reviewed source is preferred.

## Limitations

- Stripe Motion is primarily designed for WLED 2D segments.
- Version 0.2.0 uses two solid WLED colors. Independent foreground and background palettes are not yet supported.
- Performance depends on controller capability, logical matrix size, map complexity, and other enabled WLED features.
- The current implementation calculates the stripe projection for every logical pixel each frame.
- Hardware testing has currently been performed only on an original 4 MB ESP32.
- Existing presets created with an earlier version may retain slider values that produce different results after control behavior changes.

## Security notice

WLED usermods are native C++ code compiled directly into WLED firmware. Usermods run with access to the controller's hardware, network, and memory and are not sandboxed.

Review third-party source code before compiling or installing it. Prefer firmware built from reviewed source, verify published checksums when available, and keep configuration and preset backups before flashing.

## Files

- `stripe_motion.cpp`: Stripe Motion effect and usermod registration
- `library.json`: PlatformIO library manifest
- `.github/workflows/build.yml`: GitHub Actions firmware build workflow
- `LICENSE`: Project license

The `libArchive` value in `library.json` must remain `false` so the usermod registers correctly with WLED.

## Reporting issues

When reporting a problem, include:

- WLED version and commit, if known
- Stripe Motion release or commit
- ESP32 variant and flash size
- Physical LED count
- Logical 2D dimensions
- LED map in use
- Approximate frames per second
- Relevant Stripe Motion slider values
- Whether the issue also occurs on a normal rectangular matrix
- Screenshots, video, build logs, or serial output when applicable

## License

Stripe Motion is licensed under the European Union Public Licence, EUPL-1.2 or later. See `LICENSE` for the full license text.

WLED is a separate project and is also distributed under the EUPL-1.2 or later. A firmware binary containing both WLED and Stripe Motion remains subject to WLED's license requirements. When distributing a compiled firmware image, make the corresponding source code and build information available.

## Acknowledgments

Stripe Motion is built for the WLED project and its usermod interface. WLED is developed by Christian Schwinne and WLED contributors.
