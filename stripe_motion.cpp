#include "wled.h"

/*
 * Stripe Motion
 * Speed: movement speed
 * Intensity: stripe width as a percentage of each stripe cell
 * Custom 1: number of stripes across the virtual canvas
 * Custom 2: signed angle; center is vertical, left negative, right positive
 * Check 1: reverse movement direction
 * Color 1: background; Color 2: stripes
 */
static void mode_stripe_motion() {
  const uint16_t width  = SEGMENT.virtualWidth();
  const uint16_t height = SEGMENT.virtualHeight();
  if (width == 0 || height == 0) {
    SEGMENT.fill(SEGCOLOR(0));
    return;
  }

  // 1..24 complete stripe cells across the projected canvas.
  const uint8_t stripeCount = 1U + ((uint16_t)SEGMENT.custom1 * 23U / 255U);

  // The center of Angle (128) is exactly vertical. The full range is
  // approximately -90..+90 degrees so left and right are symmetric.
  const int16_t signedAngle = (int16_t)SEGMENT.custom2 - 128;
  const float angle = (float)signedAngle * (HALF_PI / 127.0f);
  const float cosA = cosf(angle);
  const float sinA = sinf(angle);

  // Projection extent keeps stripe count visually stable as angle changes.
  float projectionExtent = fabsf((float)width * cosA) + fabsf((float)height * sinA);
  if (projectionExtent < 1.0f) projectionExtent = 1.0f;
  const float period = projectionExtent / (float)stripeCount;

  // Intensity controls duty cycle rather than background gap. This allows
  // stripe and background widths to be unequal while always showing both.
  const float stripeFraction = 0.02f + ((float)SEGMENT.intensity * 0.96f / 255.0f);
  const float stripeWidth = period * stripeFraction;

  const float pixelsPerSecond = 0.25f + ((float)SEGMENT.speed * 19.75f / 255.0f);
  float offset = ((float)millis() * pixelsPerSecond) / 1000.0f;
  if (SEGMENT.check1) offset = -offset;

  const uint32_t background = SEGCOLOR(0);
  const uint32_t stripe = SEGCOLOR(1);

  if (!SEGMENT.is2D()) {
    const uint16_t length = SEGMENT.virtualLength();
    const float oneDPeriod = max(1.0f, (float)length / (float)stripeCount);
    const float oneDStripeWidth = oneDPeriod * stripeFraction;
    for (uint16_t i = 0; i < length; i++) {
      float p = fmodf((float)i + offset, oneDPeriod);
      if (p < 0.0f) p += oneDPeriod;
      SEGMENT.setPixelColor(i, p < oneDStripeWidth ? stripe : background);
    }
    return;
  }

  for (uint16_t y = 0; y < height; y++) {
    for (uint16_t x = 0; x < width; x++) {
      const float coordinate = ((float)x * cosA) + ((float)y * sinA) + offset;
      float p = fmodf(coordinate, period);
      if (p < 0.0f) p += period;
      SEGMENT.setPixelColorXY(x, y, p < stripeWidth ? stripe : background);
    }
  }
}

static const char _data_FX_STRIPE_MOTION[] PROGMEM =
  "Stripe Motion@Speed,Stripe Width,Stripe Count,Angle;Reverse;Background,Stripe;!;2";

class StripeMotionUsermod : public Usermod {
public:
  void setup() override {
    strip.addEffect(255, &mode_stripe_motion, _data_FX_STRIPE_MOTION);
  }
  void loop() override {}
};

static StripeMotionUsermod stripeMotionUsermod;
REGISTER_USERMOD(stripeMotionUsermod);
