#include "../include/enemy.h"
#include <stddef.h>
#define ENEMY_MODEL_PATH "assets/3Dmodels/zombie-walker.glb"

Enemy createEnemy(Vector3 position){
    Enemy enemy = {0};
    
    enemy.model = LoadModel(ENEMY_MODEL_PATH);
    enemy.animations = LoadModelAnimations(ENEMY_MODEL_PATH, &enemy.animationsCount);

    enemy.position = position;
    enemy.rotate = 180.0f;
    enemy.scale = 1.0f;
    enemy.active = true;
    enemy.currentAnimation = ENEMY_IDLE;
    enemy.currentFrame = 0.0f;
    enemy.animationSpeed = 30.0f;
    enemy.loopAnimation = true;

    if(enemy.model.meshCount == 0 || enemy.animationsCount == 0){
        TraceLog(LOG_ERROR, "falha ao carregar o modelo");
        enemy.active = true;
        return enemy;
    }

    TraceLog(LOG_INFO, "zumbinzin carregado: %d animacao", enemy.animationsCount);

    for(int i = 0; i < enemy.animationsCount; i++){
        TraceLog(LOG_INFO, "animacao %d: %s Z frames: %d", i, enemy.animations[i].name, enemy.animations[i].keyframeCount);
    }

    return enemy;
}

void playEnemyAnimation(Enemy *enemy, EnemyAnimation animation){
    if(!enemy->active) return;
    if(animation < 0 || animation >= enemy->animationsCount) return;

    if(enemy->currentAnimation == animation) return;
    enemy->currentAnimation = animation;
    enemy->currentFrame = 0.0f;
    enemy->loopAnimation = (animation == ENEMY_IDLE || animation == ENEMY_WALK || animation == ENEMY_RUN);
}

void updateEnemyScaled(Enemy *enemy, float deltaTime){
    if(!enemy->active) return;
    
    ModelAnimation animation = enemy->animations[enemy->currentAnimation];
    enemy->currentFrame += deltaTime * enemy->animationSpeed;

    if(enemy->currentFrame >= animation.keyframeCount){
        if(enemy->loopAnimation){        
            enemy->currentFrame = 0.0f;
        }else{
            enemy->currentFrame = animation.keyframeCount - 1;
        }
    }
    UpdateModelAnimation(enemy->model, animation, (int)enemy->currentFrame);
}

void updateEnemy(Enemy *enemy){
    updateEnemyScaled(enemy, GetFrameTime());
}

void drawEnemy(Enemy *enemy){
    if(!enemy->active) return;

    Vector3 axis = {0.0f, 1.0f, 0.0f};
    Vector3 scale = {enemy->scale, enemy->scale, enemy->scale};
    DrawModelEx(enemy->model, enemy->position, axis, enemy->rotate, scale, WHITE);
}
void unloadEnemy(Enemy *enemy){
    if(enemy->animations != NULL){
        UnloadModelAnimations(enemy->animations, enemy->animationsCount);
    }
    if(enemy->model.meshes != NULL){
        UnloadModel(enemy->model);
    }
}
