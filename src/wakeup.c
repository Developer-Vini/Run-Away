#include "../include/raylib.h"
#include "../include/raymath.h"
#include "../include/wakeup.h"


#include <stdio.h>

static float smoothStep(float value){
    value = Clamp(value, 0.0f, 1.0f);
    return value * value * (3.0f - 2.0f * value);
}


static float getEyeAlpha(float time){
    if(time < 0.35f) return 1.0f;
    if(time < 0.65f) return 1.0f - smoothStep((time - 0.35f)) / (0.30f);
    if(time < 0.82f) return smoothStep((time - 0.65f) / 0.17f);
    if(time < 1.08f) return 1.0f - smoothStep((time - 0.82f)) / (0.26f);
    if(time < 1.20f) return smoothStep((time - 1.08f) / 0.12f);
    if(time < 1.50f) return 1.0f - smoothStep((time - 1.20f) / 0.30f);
    return 0.0f;
}

void startWakeUpCutscene(WakeUpCutscene *scene, GameCamera *camera){
    scene->active = true;
    scene->timer = 0.0f;
    scene->startPosition = camera->camera.position;
    scene->startTarget = camera->camera.target;
}

void updateWakeUpCutscene(WakeUpCutscene *scene, GameCamera *camera){
    if(!scene->active) return;

    // scene->timer += GetFrameTime();
    float deltaTime = GetFrameTime();
    if(deltaTime > 0.1f){
        deltaTime = 0.0f;
    }

    float speed = 0.5f;
    scene->timer += deltaTime * speed;
    // printf("cutscene: %.2f\n", scene->timer);

    Vector3 raisedPos = Vector3Add(scene->startPosition, (Vector3){0.0f, 0.35f, 0.15f});
    Vector3 sittingPos = Vector3Add(scene->startPosition, (Vector3){-0.70f, 0.35f, 0.15f});
    Vector3 frontTarget = Vector3Add(raisedPos, (Vector3){0.0f, 0.15f, 5.0f});
    Vector3 leftTarget = Vector3Add(raisedPos, (Vector3){-5.0f, 0.10f, 0.0f});
    Vector3 sittingTarget = Vector3Add(scene->startPosition, (Vector3){-5.0f, 0.10, 0.0f});

    if(scene->timer < 1.5f){
        camera->camera.position = scene->startPosition;
        camera->camera.target = scene->startTarget;
    } else if(scene->timer < 3.5f){
        float progress = smoothStep((scene->timer - 1.5f) / 2.0f);
        camera->camera.position =  Vector3Lerp(scene->startPosition, raisedPos, progress);
        camera->camera.target = Vector3Lerp(scene->startTarget, frontTarget, progress);
    }else if(scene->timer < 4.2f){
        float progress = smoothStep((scene->timer - 3.5f) / 0.7f);
        camera->camera.position = raisedPos;
        camera->camera.target = Vector3Lerp(frontTarget, leftTarget, progress);
    }else if(scene->timer < 5.2){
        float progress = smoothStep((scene->timer - 4.2f) / 1.0f);
        camera->camera.position = Vector3Lerp(raisedPos, sittingPos, progress);
        camera->camera.target = Vector3Lerp(leftTarget, sittingTarget, progress);
    }else{
        camera->camera.position = sittingPos;
        camera->camera.target  = sittingTarget;

        scene->active = false;
    }
}

void drawWakeUpCutscene(WakeUpCutscene *scene){
    if(!scene->active) return;

    float alpha = getEyeAlpha(scene->timer);

    if(alpha > 0.01f){
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),  (Color){0, 0, 0, (unsigned char)(alpha * 255)});
    }
}