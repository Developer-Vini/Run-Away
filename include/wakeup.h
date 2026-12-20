#ifndef WAKEUP_H
#define WAKEUP_H

#include "camera.h"

typedef struct {
    float timer;
    bool active;
    Vector3 startPosition;
    Vector3 fowardDirection;
}WakeUpCutscene;


void startWakeUpCutscene(WakeUpCutscene *scene, GameCamera *camera);
void updateWakeUpCutscene(WakeUpCutscene *scene, GameCamera *camera);
void drawWakeUpCutscene(WakeUpCutscene *scene);

#endif
