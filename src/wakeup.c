#include "../include/raylib.h"
#include "../include/raymath.h"
#include "../include/wakeup.h"


static float smoothStep(float value){
    value = Clamp(value, 0.0f, 1.0f);
    return value * value * (3.0f - 2.0f * value);
}


static float getEyeAlpha(float time){
    if(time < 0.20f) return 1.0f;
    if(time < 0.55f) return 1.0f - (time - 0.20f) / (0.35f);
    if(time < 0.72f) return 1.0f;
    if(time < 1.05f) return 1.0f - (time - 0.72f) / (0.33f);
    if(time < 1.22f) return 1.0f;
    if(time < 1.60f) return 1.0f - (time - 1.22f) / (0.38f);
    if(time < 1.78f) return 1.0f;
    if(time < 2.15f) return 1.0f - (time - 1.78f) / (0.37f);
    return 0.0f;
}

void startWakeUpCutscene(WakeUpCutscene *scene, GameCamera *camera){
    scene->active = true;
    scene->timer = 0.0f;
    scene->startPosition = camera->camera.position;
    scene->startTarget = camera->camera.target;
}
