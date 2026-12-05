#include "wled.h"

/*
 * WLED Stripe Motion v0.3.0
 *
 * Speed: movement speed
 * Intensity: stripe width as a percentage of each stripe cell
 * Custom 1: number of stripes across the virtual canvas
 * Custom 2: signed angle; center is vertical, left negative, right positive
 * Check 1: reverse movement direction
 * Check 2: use the segment palette for foreground stripes
 * Color 1: solid background
 * Color 2: solid stripe color and palette fallback color
 */
static void mode_stripe_motion() {
  const uint16_t width  = SEGMENT.virtualWidth();
  const uint16_t height = SEGMENT.virtualHeight();

  if (width == 0 || height == 0) {
    SEGMENT.fill(SEGCOLOR(0));
    return;
  }

  const uint8_t stripeCount = 1U + ((uint16_t)SEGMENT.custom1 * 23U / 255U);

  // 128 is exactly vertical. The slider spans approximately -90 to +90 degrees.
  const int16_t signedAngle = (int16_t)SEGMENT.custom2 - 128;
  const float angle = (float)signedAngle * (HALF_PI / 127.0f);
  const float cosA = cosf(angle);
  const float sinA = sinf(angle);

  // Keep the apparent stripe count reasonably stable as the pattern rotates.
  float projectionExtent = fabsf((float)width * cosA) + fabsf((float)height * sinA);
  if (projectionExtent < 1.0f) projectionExtent = 1.0f;
  const float period = projectionExtent / (float)stripeCount;

  // 2..98 percent duty cycle so both background and foreground remain visible.
  const float stripeFraction = 0.02f + ((float)SEGMENT.intensity * 0.96f / 255.0f);
  const float stripeWidth = period * stripeFraction;

  const float pixelsPerSecond = 0.25f + ((float)SEGMENT.speed * 19.75f / 255.0f);
  float offset = ((float)millis() * pixelsPerSecond) / 1000.0f;
  if (SEGMENT.check1) offset = -offset;

  // Palette motion is intentionally slower than geometric stripe motion.
  // The chosen palette is sampled only for foreground pixels when check2 is on.
  const uint8_t paletteMotion = (uint8_t)((millis() * (1U + SEGMENT.speed / 16U)) >> 8);
  const uint32_t background = SEGCOLOR(0);
  const uint32_t solidStripe = SEGCOLOR(1);

  if (!SEGMENT.is2D()) {
    const uint16_t length = SEGMENT.virtualLength();
    const float oneDPeriod = max(1.0f, (float)length / (float)stripeCount);
    const float oneDStripeWidth = oneDPeriod * stripeFraction;

    for (uint16_t i = 0; i < length; i++) {
      float p = fmodf((float)i + offset, oneDPeriod);
      if (p < 0.0f) p += oneDPeriod;

      if (p < oneDStripeWidth) {
        const uint8_t paletteIndex = (uint8_t)(((uint32_t)i * 255U / max<uint16_t>(1U, length - 1U)) + paletteMotion);
        const uint32_t stripeColor = SEGMENT.check2
          ? SEGMENT.color_from_palette(paletteIndex, false, true, 1)
          : solidStripe;
        SEGMENT.setPixelColor(i, stripeColor);
      } else {
        SEGMENT.setPixelColor(i, background);
      }
    }
    return;
  }

  for (uint16_t y = 0; y < height; y++) {
    for (uint16_t x = 0; x < width; x++) {
      const float coordinate = ((float)x * cosA) + ((float)y * sinA) + offset;
      float p = fmodf(coordinate, period);
      if (p < 0.0f) p += period;

      if (p < stripeWidth) {
        // Sample along the projected stripe field so color bands follow the angle.
        const float normalized = coordinate / projectionExtent;
        const uint8_t paletteIndex = (uint8_t)((int32_t)(normalized * 255.0f) + paletteMotion);
        const uint32_t stripeColor = SEGMENT.check2
          ? SEGMENT.color_from_palette(paletteIndex, false, true, 1)
          : solidStripe;
        SEGMENT.setPixelColorXY(x, y, stripeColor);
      } else {
        SEGMENT.setPixelColorXY(x, y, background);
      }
    }
  }
}

static const char _data_FX_STRIPE_MOTION[] PROGMEM =
  "Stripe Motion@Speed,Stripe Width,Stripe Count,Angle;Reverse,Palette Stripes;Background,Stripe;!;2";

class StripeMotionUsermod : public Usermod {
public:
  void setup() override {
    strip.addEffect(255, &mode_stripe_motion, _data_FX_STRIPE_MOTION);
  }

  void loop() override {}
};

static StripeMotionUsermod stripeMotionUsermod;
REGISTER_USERMOD(stripeMotionUsermod);
