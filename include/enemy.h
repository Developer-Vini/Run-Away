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

typedef struct{
    Model model;
    Vector3 position;
    ModelAnimation *animations;
    float rotate;
    EnemyAnimation currentAnimation;
    float currentFrame;
    float animationSpeed;
    int animationsCount;
    float scale;  
    bool active;
    bool loopAnimation;
} Enemy;


Enemy createEnemy(Vector3 position);
void playEnemyAnimation(Enemy *enemy, EnemyAnimation animation);
void updateEnemy(Enemy *enemy);
void updateEnemyScaled(Enemy *enemy, float deltaTime);
void drawEnemy(Enemy *enemy);
void unloadEnemy(Enemy *enemy);


#endif