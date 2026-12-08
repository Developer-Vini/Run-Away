#include  "../include/crosshair.h"
#include "../include/raylib.h"

void drawCrosshair(bool moving, bool shoting){

    static float spread = 0.0f;
    static float recoil = 0.0f;

    float deltaTime = GetFrameTime();

    float targetSpread = moving ? 5.0f : 0.0f;

    spread += (targetSpread - spread) * deltaTime * 10.0f;

    if(shoting){
        recoil = 9.0f;
    }

    recoil += (0.0f - recoil) * deltaTime * 8.0f;

    int centerX = GetScreenWidth() / 2;
    int centerY = GetScreenHeight() / 2;

    int gap = 4 + (int)(spread + recoil);

    Color color = WHITE;

    DrawLine(centerX, centerY - gap - 6, centerX, centerY - gap, color);
    DrawLine(centerX, centerY + gap, centerX, centerY + gap + 6, color);
    DrawLine(centerX - gap - 6, centerY, centerX - gap, centerY, color);
    DrawLine(centerX + gap, centerY, centerX  + gap + 6, centerY, color);
}