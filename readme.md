# WLED Stripe Motion

Stripe Motion is a custom animated stripe effect for WLED 2D segments. It draws parallel stripes over a background and supports solid colors, palette-colored stripes, palette-colored backgrounds, adjustable stripe width and count, signed angle control, and reversible movement.

## Features

- Animated parallel stripes for WLED 2D segments
- Adjustable movement speed
- Adjustable foreground stripe width
- Adjustable stripe count
- Signed angle control centered on vertical
- Reverse movement direction
- Solid or palette-colored foreground stripes
- Solid or palette-colored background
- Independent solid fallback colors for the background and stripes
- Basic 1D fallback mode
- GitHub Actions workflow for building a generic ESP32 OTA image

## Effect controls

| WLED control | Purpose |
| --- | --- |
| Speed | Controls stripe travel speed |
| Stripe Width | Sets the percentage of each repeating cell occupied by the foreground stripe |
| Stripe Count | Sets approximately 1 to 24 stripes across the projected canvas |
| Angle | Center is vertical; left applies a negative angle; right applies a positive angle |
| Reverse | Reverses geometric stripe movement |
| Palette Stripes | Uses the selected WLED palette for foreground stripes |
| Palette Background | Uses the selected WLED palette for the background |
| Background | Solid background color and background palette fallback |
| Stripe | Solid stripe color and stripe palette fallback |
| Color palette | Standard WLED palette used by enabled palette modes |

The three option buttons appear at the bottom of the expanded effect panel. Depending on the WLED interface version, the effect-list row may not display a vertical three-dot options indicator even though the option buttons are present and functional.

## Color modes

| Palette Stripes | Palette Background | Result |
| --- | --- | --- |
| Off | Off | Solid background and solid stripes |
| On | Off | Solid background and palette-colored stripes |
| Off | On | Palette-colored background and solid stripes |
| On | On | Palette-colored background and palette-colored stripes |

When both palette modes are enabled, background sampling is shifted by half a palette cycle to help distinguish the background from the foreground stripes.

## Stripe width

Stripe Width controls the foreground duty cycle independently of Stripe Count.

- Approximately 25% produces narrow foreground stripes and a background about three times wider.
- Approximately 50% produces roughly equal foreground and background widths.
- Approximately 75% produces wide foreground stripes and a narrow background.

The implemented range is approximately 2% to 98%, ensuring that both regions remain visible at the slider extremes.

## Angle behavior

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

Stripe Motion is primarily intended for 2D use. A 1D segment displays moving bands, but Angle has no meaningful visual effect in 1D mode.

## Tested configuration

Stripe Motion v0.4.0 has been tested with:

- WLED 17.0.0-dev
- Original ESP32, processor ESP32-D0WD-V3
- 4 MB flash
- 800 physical LEDs
- WLED 2D mapping with 4,840 logical positions
- A SparkleMap-generated LED map

Other ESP32 variants and installation sizes may work but have not yet been hardware-tested by the project author. ESP8266 is not currently listed as supported.

## Installation from source

Compiling from reviewed source is the recommended installation method.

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

The repository can also be referenced directly from GitHub:

```ini
custom_usermods =
  ${env:esp32dev.custom_usermods}
  https://github.com/StodgyWaif/wled-usermod-stripe-motion.git#v0.4.0
```

Build and upload the selected PlatformIO environment.

## GitHub Actions build

The included workflow compiles current upstream WLED with Stripe Motion for the generic 4 MB `esp32dev` target. Each artifact records the exact WLED and Stripe Motion commits used for that build.

A successful artifact contains:

```text
WLED_ESP32_Stripe_Motion_OTA.bin
BUILD-INFO.txt
SHA256SUMS.txt
stripe-motion-library.json
```

The generic `esp32dev` image is not intended for ESP32-C3, ESP32-S2, ESP32-S3, ESP8266, Ethernet-specific builds, or controllers requiring a specialized WLED environment.

## OTA installation

Before installing custom firmware, back up:

- WLED configuration
- WLED presets
- LED map files such as `ledmap.json`
- Usermod-specific settings

Then:

1. Open the WLED web interface.
2. Go to **Config > Security & Updates**.
3. Find **Manual OTA Update**.
4. Select `WLED_ESP32_Stripe_Motion_OTA.bin`.
5. Start the update.
6. Do not disconnect power or network access during the upload and restart.
7. After WLED restarts, confirm LED preferences, the 2D map, usermod settings, and presets before operating at high brightness.

Only install a precompiled image when its target matches the controller. Building from reviewed source is preferred.

## Limitations

- Primarily designed for WLED 2D segments
- Uses the segment's one selected WLED palette for both palette modes
- Does not provide two independently selectable palettes
- Palette color motion is tied to effect speed at a slower rate
- Reverse changes geometric stripe motion but does not reverse palette color motion
- Performance depends on controller capability, logical matrix size, mapping complexity, and other enabled WLED features
- Hardware-tested only on an original 4 MB ESP32 so far
- Presets from earlier versions may retain slider or checkbox values that behave differently after updates

## Security notice

WLED usermods are native C++ code compiled directly into WLED firmware. Usermods run with access to controller hardware, network, and memory and are not sandboxed.

Review third-party source before compiling or installing it. Prefer firmware built from reviewed source, verify published checksums, and retain configuration and preset backups before flashing.

## Files

- `stripe_motion.cpp`: effect implementation and usermod registration
- `library.json`: PlatformIO library manifest
- `.github/workflows/build.yml`: GitHub Actions firmware workflow
- `LICENSE`: project license

The `libArchive` value in `library.json` must remain `false` so self-registration works correctly with WLED.

## Reporting issues

Please include:

- WLED version and commit
- Stripe Motion release or commit
- ESP32 variant and flash size
- Physical LED count
- Logical 2D dimensions
- LED map in use
- Approximate frames per second
- Stripe Motion settings and palette mode
- Whether the issue occurs on a normal rectangular matrix
- Screenshots, video, build logs, or serial output when applicable

## License

Stripe Motion is licensed under the European Union Public Licence, EUPL-1.2 or later. See `LICENSE` for the complete license text.

WLED is a separate project distributed under EUPL-1.2 or later. A firmware binary containing both WLED and Stripe Motion remains subject to WLED's license requirements. When distributing compiled firmware, make the corresponding source and build information available.

## Acknowledgments

Stripe Motion is built for the WLED project and its usermod interface. WLED is developed by Christian Schwinne and WLED contributors.
