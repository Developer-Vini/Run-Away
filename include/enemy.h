#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"

typedef enum {
    ENEMY_IDLE,
    ENEMY_WALK,
    ENEMY_RUN,
    ENEMY_ATTACK,
    ENEMY_BITE,
    ENEMY_HIT,
    ENEMY_DEATH,
    ENEMY_SCREAM
} EnemyAnimation;

#endif