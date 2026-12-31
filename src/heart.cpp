#include <Arduino.h>
#include "config.h"
#include "heart.h"

// The area the heart can grow into
static const int AREA_W = 200;
static const int AREA_H = 190;
static const int CENTER_X = 100;
static const int CENTER_Y = 60;

// Soft edges, each pixel is split 4 by 4 and shaded by how much of it the heart covers
static const int PARTS = 4;
static const int SHADES = PARTS * PARTS;

// Gentle start and stop, x goes from 0 to 1
static float ease(float x)
{
    return x * x * (3.0f - 2.0f * x);
}

// One lub or dub, a quick squeeze out then a slower relax
static float swell(int time, int startTime)
{
    float progress = (time - startTime) / (float)BEAT_MS;

    if (progress <= 0.0f || progress >= 1.0f)
        return 0.0f;
    if (progress < 0.3f)
        return ease(progress / 0.3f);
    return ease((1.0f - progress) / 0.7f);
}

static float sizeWhileBeating(uint32_t elapsed)
{
    int timeInCycle = elapsed % CYCLE_MS;
    float lub = swell(timeInCycle, 0);
    float dub = swell(timeInCycle, DUB_START_MS) * DUB_STRENGTH;
    return REST_SIZE + BEAT_GROWTH * (lub + dub);
}

// Add the parts of each pixel that are between left and right
static void addSpan(uint8_t *shades, float left, float right)
{
    // Count in quarter pixels
    int from = max(0, (int)lroundf(left * PARTS));
    int to = min(AREA_W * PARTS, (int)lroundf(right * PARTS));

    for (int x = from / PARTS; x * PARTS < to; x++)
        shades[x] += min(to, (x + 1) * PARTS) - max(from, x * PARTS);
}

// A thin slice of the heart at height y: two circles on top and a point below
static void addSlice(uint8_t *shades, float size, float y)
{
    float spread = size * 0.9f;   // Circle distance from the middle
    float corner = size * 0.707f; // Where the sides meet the circles
    float down = y - CENTER_Y;    // Distance below the circle centers

    if (down > corner) // The point
    {
        float half = spread + 2 * corner - down;
        if (half > 0)
            addSpan(shades, CENTER_X - half, CENTER_X + half);
        return;
    }

    if (down < -size) // Above the heart
        return;

    float half = sqrtf(size * size - down * down); // Half the width of one circle
    float gap = spread - half;                     // Middle to the inside of a circle

    if (down >= 0 || gap <= 0)
    {
        addSpan(shades, CENTER_X - spread - half, CENTER_X + spread + half);
    }
    else // The dip between the two circles
    {
        addSpan(shades, CENTER_X - spread - half, CENTER_X - gap);
        addSpan(shades, CENTER_X + gap, CENTER_X + spread + half);
    }
}

// Shade of every pixel in one row, 0 is background and SHADES is solid heart
static void shadeRow(uint8_t *shades, float size, int y)
{
    memset(shades, 0, AREA_W);

    if (size <= 0) // Size 0 means no heart
        return;

    for (int i = 0; i < PARTS; i++)
        addSlice(shades, size, y + (i + 0.5f) / PARTS);
}

// Blend one color channel from the background to the heart
static int mix(int from, int to, int shade)
{
    return from + (to - from) * shade / SHADES;
}

// RGB565 packs 5 bits of red, 6 of green and 5 of blue
static uint16_t shadeColor(int shade, uint16_t color)
{
    int red = mix(BACKGROUND_COLOR >> 11, color >> 11, shade);
    int green = mix((BACKGROUND_COLOR >> 5) & 0x3F, (color >> 5) & 0x3F, shade);
    int blue = mix(BACKGROUND_COLOR & 0x1F, color & 0x1F, shade);
    return (red << 11) | (green << 5) | blue;
}

Heart::Heart(Adafruit_ILI9341 &display) : display(display) {}

void Heart::beat()
{
    uint32_t now = millis();

    // If already beating, keep the rhythm so the heart doesnt jump
    if (beating)
        beatStartedAt = now - (now - beatStartedAt) % CYCLE_MS;
    else
        beatStartedAt = now;

    beating = true;
}

void Heart::turnPink()
{
    if (pink)
        return;

    pink = true;
    sizeOnScreen = 0; // Draws the whole heart again in the new color
}

void Heart::update()
{
    uint32_t elapsed = millis() - beatStartedAt;
    if (elapsed >= (uint32_t)CYCLE_MS * BEATS_PER_TAP)
        beating = false;

    float size = REST_SIZE;
    if (beating)
        size = sizeWhileBeating(elapsed);

    // Only redraw when the size changes enough to see
    if (fabsf(size - sizeOnScreen) >= 0.1f)
    {
        draw(size);
        sizeOnScreen = size;
    }
}

// Only send the pixels that changed, sending the whole area made the screen flash
void Heart::draw(float size)
{
    const int left = HEART_X - CENTER_X;
    const int top = HEART_Y - CENTER_Y;

    uint8_t before[AREA_W];
    uint8_t after[AREA_W];
    uint16_t colors[AREA_W];
    uint16_t color = pink ? HEART_COLOR : STATUS_OFF_COLOR;

    display.startWrite();
    for (int y = 0; y < AREA_H; y++)
    {
        shadeRow(before, sizeOnScreen, y);
        shadeRow(after, size, y);

        int x = 0;
        while (x < AREA_W)
        {
            if (before[x] == after[x])
            {
                x++;
                continue;
            }

            // Send neighbouring changed pixels together
            int start = x;
            int count = 0;
            while (x < AREA_W && before[x] != after[x])
                colors[count++] = shadeColor(after[x++], color);

            display.setAddrWindow(left + start, top + y, count, 1);
            display.writePixels(colors, count);
        }
    }
    display.endWrite();
}