#include "wled.h"

/*
 * Stripe Motion
 *
 * A 2D WLED effect that draws a solid background with animated parallel
 * stripes. The stripe field can be rotated from vertical through diagonal
 * to horizontal and can travel in either direction.
 *
 * Controls:
 *   Speed      - travel speed
 *   Intensity  - stripe thickness
 *   Custom 1   - gap/spacing between stripes
 *   Custom 2   - angle (0 = vertical, 128 ~= diagonal, 255 = horizontal)
 *   Check 1    - reverse direction
 *   Color 1    - background
 *   Color 2    - stripe
 */

static void mode_stripe_motion() {
  const uint16_t width  = SEGMENT.virtualWidth();
  const uint16_t height = SEGMENT.virtualHeight();

  if (width == 0 || height == 0) {
    SEGMENT.fill(SEGCOLOR(0));
    return;
  }

  // Thickness is 1..about half of the smaller useful matrix dimension.
  const uint16_t largerDimension = (width > height) ? width : height;
  const uint16_t maxThickness = (largerDimension > 32U) ? 32U : ((largerDimension < 1U) ? 1U : largerDimension);
  const uint16_t thickness = 1 + ((uint32_t)SEGMENT.intensity * (maxThickness - 1) / 255U);

  // custom1 adds a gap after each stripe. Keeping the period >= thickness + 1
  // guarantees that both colors remain visible.
  const uint32_t doubledDimension = (uint32_t)largerDimension * 2U;
  const uint16_t maxGap = (doubledDimension > 64U) ? 64U : ((doubledDimension < 1U) ? 1U : (uint16_t)doubledDimension);
  const uint16_t gap = 1 + ((uint32_t)SEGMENT.custom1 * (maxGap - 1) / 255U);
  const uint16_t period = thickness + gap;

  // Map custom2 to 0..90 degrees. 0 degrees produces vertical stripes
  // because the stripe coordinate varies along X.
  const float angle = (float)SEGMENT.custom2 * (HALF_PI / 255.0f);
  const float cosA = cosf(angle);
  const float sinA = sinf(angle);

  // A speed of zero should still animate slowly in WLED, while 255 is fast.
  const uint32_t frame = millis();
  const float pixelsPerSecond = 0.25f + ((float)SEGMENT.speed * 19.75f / 255.0f);
  float offset = ((float)frame * pixelsPerSecond) / 1000.0f;
  if (SEGMENT.check1) offset = -offset;

  const uint32_t background = SEGCOLOR(0);
  const uint32_t stripe = SEGCOLOR(1);

  if (!SEGMENT.is2D()) {
    // Graceful 1D fallback: moving bands along the strip.
    const uint16_t length = SEGMENT.virtualLength();
    for (uint16_t i = 0; i < length; i++) {
      float p = fmodf((float)i + offset, (float)period);
      if (p < 0.0f) p += period;
      SEGMENT.setPixelColor(i, p < thickness ? stripe : background);
    }
    return;
  }

  for (uint16_t y = 0; y < height; y++) {
    for (uint16_t x = 0; x < width; x++) {
      const float stripeCoordinate = ((float)x * cosA) + ((float)y * sinA) + offset;
      float p = fmodf(stripeCoordinate, (float)period);
      if (p < 0.0f) p += period;
      SEGMENT.setPixelColorXY(x, y, p < thickness ? stripe : background);
    }
  }
}

// Effect metadata: four sliders, one direction checkbox, and two color slots.
static const char _data_FX_STRIPE_MOTION[] PROGMEM =
  "Stripe Motion@Speed,Thickness,Spacing,Angle;Reverse;Background,Stripe;!;2";

class StripeMotionUsermod : public Usermod {
public:
  void setup() override {
    strip.addEffect(255, &mode_stripe_motion, _data_FX_STRIPE_MOTION);
  }

  // Usermod::loop() is pure virtual in current WLED builds, so every
  // usermod must provide it even when no recurring background work is needed.
  void loop() override {}
};

static StripeMotionUsermod stripeMotionUsermod;
REGISTER_USERMOD(stripeMotionUsermod);
