#include  "../include/crosshair.h"
#include "../include/raylib.h"

void drawCrosshair(void){
    int centerX = GetScreenWidth() / 2;
    int centerY = GetScreenHeight() / 2;

    Color color = WHITE;

    DrawLine(centerX, centerY - 10, centerX, centerY - 4, color);
    DrawLine(centerX, centerY + 4, centerX, centerY + 10, color);
    DrawLine(centerX - 10, centerY, centerX - 4, centerY, color);
    DrawLine(centerX + 4, centerY, centerX  + 10, centerY, color);
}