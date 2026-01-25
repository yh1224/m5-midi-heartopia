#include <M5Unified.h>

#include "app/display.h"
#include "app/midi.h"

static bool prevPressed[37] = {false};

void resetDisplay(const bool settingsMode)
{
    M5.Display.fillScreen(TFT_BLACK);
    drawButtons(208, M5.Display.width(), 32, settingsMode, settingsMode);
}

void drawButtons(const int startY, const int width, const int height, const bool buttonA, const bool buttonC)
{
    const int buttonWidth = width / 3;

    // Draw three button frames
    for (int i = 0; i < 3; i++) {
        const int x = i * buttonWidth;
        M5.Display.drawRect(x + 2, startY, buttonWidth - 2, height, TFT_DARKGRAY);
    }

    const int y = startY + height / 2;
    const int size = height / 4;

    // Button A
    if (buttonA) {
        const int xa = buttonWidth / 2;
        M5.Display.fillTriangle(
            xa - size / 2, y, // Left point
            xa + size / 2, y - size, // Top right
            xa + size / 2, y + size, // Bottom right
            TFT_WHITE
        );
    }

    // Button B
    const int xb = buttonWidth + buttonWidth / 2;
    M5.Display.fillTriangle(
        xb, y + size / 2, // Bottom point
        xb - size, y - size / 2, // Top left
        xb + size, y - size / 2, // Top right
        TFT_WHITE
    );

    // Button C
    if (buttonC) {
        const int xc = 2 * buttonWidth + buttonWidth / 2;
        M5.Display.fillTriangle(
            xc + size / 2, y, // Right point
            xc - size / 2, y - size, // Top left
            xc - size / 2, y + size, // Bottom left
            TFT_WHITE
        );
    }
}
