#ifndef WAKEUP_H
#define WAKEUP_H

#include "camera.h"

typedef struct {
    float timer;
    bool active;
    Vector3 startPosition;
    Vector3 fowardDirection;

    CutsceneType type;
} Cutscene;

#endif