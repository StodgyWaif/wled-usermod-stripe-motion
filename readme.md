# WLED Stripe Motion usermod

`Stripe Motion` is a custom WLED 2D effect that places animated parallel stripes over a solid background. It is intended for matrices and irregular installations represented as WLED 2D segments, including maps produced for WLED by tools such as SparkleMap.

## Current controls

| WLED control | Purpose |
| --- | --- |
| Speed | Stripe travel speed |
| Intensity / Thickness | Width of each stripe |
| Custom 1 / Spacing | Gap between stripes |
| Custom 2 / Angle | Vertical through diagonal to horizontal |
| Reverse | Reverses travel direction |
| Color 1 / Background | Solid background color |
| Color 2 / Stripe | Stripe color |

Angle uses the standard 8-bit WLED custom slider: `0` is vertical, approximately `128` is a 45-degree diagonal, and `255` is horizontal.

This first version uses two solid WLED colors. Independent background and stripe palettes are planned for a later version because standard WLED effect metadata exposes one palette selector, not two independent palette selectors.

## Requirements

- WLED with usermod support
- An ESP32-class controller is recommended for 2D effects
- A configured WLED 2D matrix or 2D segment
- PlatformIO for compiling custom firmware

A 1D segment is supported as a fallback and displays moving bands, but angle has no meaningful effect in 1D.

## Local development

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

Build and upload the `esp32dev_stripe_motion` environment from PlatformIO. Back up the WLED configuration and presets before flashing custom firmware.

## Git-based build reference

After publishing this repository, it can also be added directly:

```ini
custom_usermods =
  ${env:esp32dev.custom_usermods}
  https://github.com/YOUR-USER/wled-usermod-stripe-motion.git#main
```

## Files

- `stripe_motion.cpp`: effect implementation and usermod registration
- `library.json`: PlatformIO library manifest; `libArchive` must remain `false`
- `.github/workflows/build.yml`: compiles the usermod against current WLED on pushes, pull requests, manual runs, and a nightly schedule

## Status

Version `0.1.0` is an initial implementation intended for compile testing and hardware validation before public release.
