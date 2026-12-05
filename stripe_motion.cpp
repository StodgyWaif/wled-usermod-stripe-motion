#include "wled.h"

/* WLED Stripe Motion v0.4.0
 * Check 1: reverse movement
 * Check 2: palette foreground stripes
 * Check 3: palette background
 */
static void mode_stripe_motion() {
  const uint16_t width = SEGMENT.virtualWidth();
  const uint16_t height = SEGMENT.virtualHeight();
  if (width == 0 || height == 0) { SEGMENT.fill(SEGCOLOR(0)); return; }

  const uint8_t stripeCount = 1U + ((uint16_t)SEGMENT.custom1 * 23U / 255U);
  const int16_t signedAngle = (int16_t)SEGMENT.custom2 - 128;
  const float angle = (float)signedAngle * (HALF_PI / 127.0f);
  const float cosA = cosf(angle);
  const float sinA = sinf(angle);
  float projectionExtent = fabsf((float)width * cosA) + fabsf((float)height * sinA);
  if (projectionExtent < 1.0f) projectionExtent = 1.0f;
  const float period = projectionExtent / (float)stripeCount;
  const float stripeFraction = 0.02f + ((float)SEGMENT.intensity * 0.96f / 255.0f);
  const float stripeWidth = period * stripeFraction;

  const float pixelsPerSecond = 0.25f + ((float)SEGMENT.speed * 19.75f / 255.0f);
  float offset = ((float)millis() * pixelsPerSecond) / 1000.0f;
  if (SEGMENT.check1) offset = -offset;

  const uint8_t paletteMotion = (uint8_t)((millis() * (1U + SEGMENT.speed / 16U)) >> 8);
  const uint32_t solidBackground = SEGCOLOR(0);
  const uint32_t solidStripe = SEGCOLOR(1);

  if (!SEGMENT.is2D()) {
    const uint16_t length = SEGMENT.virtualLength();
    const float oneDPeriod = max(1.0f, (float)length / (float)stripeCount);
    const float oneDStripeWidth = oneDPeriod * stripeFraction;
    const uint16_t denominator = (length > 1U) ? (length - 1U) : 1U;
    for (uint16_t i = 0; i < length; i++) {
      float p = fmodf((float)i + offset, oneDPeriod);
      if (p < 0.0f) p += oneDPeriod;
      const uint8_t paletteIndex = (uint8_t)(((uint32_t)i * 255U / denominator) + paletteMotion);
      if (p < oneDStripeWidth) {
        SEGMENT.setPixelColor(i, SEGMENT.check2 ? SEGMENT.color_from_palette(paletteIndex, false, true, 1) : solidStripe);
      } else {
        SEGMENT.setPixelColor(i, SEGMENT.check3 ? SEGMENT.color_from_palette(paletteIndex + 128U, false, true, 0) : solidBackground);
      }
    }
    return;
  }

  for (uint16_t y = 0; y < height; y++) {
    for (uint16_t x = 0; x < width; x++) {
      const float coordinate = ((float)x * cosA) + ((float)y * sinA) + offset;
      float p = fmodf(coordinate, period);
      if (p < 0.0f) p += period;
      const float normalized = coordinate / projectionExtent;
      const uint8_t paletteIndex = (uint8_t)((int32_t)(normalized * 255.0f) + paletteMotion);
      if (p < stripeWidth) {
        SEGMENT.setPixelColorXY(x, y, SEGMENT.check2 ? SEGMENT.color_from_palette(paletteIndex, false, true, 1) : solidStripe);
      } else {
        SEGMENT.setPixelColorXY(x, y, SEGMENT.check3 ? SEGMENT.color_from_palette(paletteIndex + 128U, false, true, 0) : solidBackground);
      }
    }
  }
}

static const char _data_FX_STRIPE_MOTION[] PROGMEM =
  "Stripe Motion@Speed,Stripe Width,Stripe Count,Angle,,Reverse,Palette Stripes,Palette Background;Background,Stripe;!;2";

class StripeMotionUsermod : public Usermod {
public:
  void setup() override { strip.addEffect(255, &mode_stripe_motion, _data_FX_STRIPE_MOTION); }
  void loop() override {}
};
static StripeMotionUsermod stripeMotionUsermod;
REGISTER_USERMOD(stripeMotionUsermod);
