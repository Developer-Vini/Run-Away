#include "../include/scenes/zombie_scene.h"
#include "../include/raylib.h"
#include <math.h>

static bool isZombieHeadHit(Enemy *zombie, Camera3D camera){
    if(!zombie->active) return false;

    Vector3 headPosition = { zombie->position.x, zombie->position.y + 1.40, zombie->position.z};
    Vector3 foward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    Vector3 toZombie = Vector3Subtract(headPosition, camera.position);
    float distance = Vector3Length(toZombie);

    if(distance <= 0.0f || distance > 100.0f) return false;

    Vector3 direction = Vector3Scale(toZombie, 1.0f / distance);
    float alignment = Vector3DotProduct(foward, direction);

    return alignment >= 0.90f;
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
void initZombieScene(ZombieScene *scene){
    *scene = (ZombieScene){0};

    scene->state = ZOMBIE_SCENE_INACTIVE;
    scene->keyETexture = LoadTexture("assets/images/key_e.png");
}

void spawZombieScene(ZombieScene *scene, Vector3 position){
    scene->enemy = createEnemy(position);
    playEnemyAnimation(&scene->enemy, ENEMY_IDLE);
    
    scene->spawned = scene->enemy.active;
    scene->state = scene->spawned ? ZOMBIE_SCENE_WAKING : ZOMBIE_SCENE_INACTIVE;
    scene->timer = 0.0f;
}

bool zombieSceneLocksPlayer(ZombieScene *scene){
    switch(scene->state){
        case ZOMBIE_SCENE_WAKING:
        case ZOMBIE_SCENE_STARE:
        case ZOMBIE_SCENE_LUNGE:
        case ZOMBIE_SCENE_RECOVER:
        case ZOMBIE_SCENE_AIM:
        case ZOMBIE_SCENE_DODGE:
        case ZOMBIE_SCENE_QTE:
        case ZOMBIE_SCENE_APPROACH:
        case ZOMBIE_SCENE_ATTACK:
            return true;
        default:    
            return false;
    }
}

bool zombieSceneCanFire(ZombieScene *scene){
    return !scene->spawned || scene->state == ZOMBIE_SCENE_AIM || scene->state == ZOMBIE_SCENE_DONE || scene->state == ZOMBIE_SCENE_INACTIVE;
}

void drawZombieScene(ZombieScene *scene){
    if(scene->spawned && scene->state != ZOMBIE_SCENE_WAKING && scene->enemy.active && scene->state != ZOMBIE_SCENE_INACTIVE){
        drawEnemy(&scene->enemy);
    }
}

void updateZombieScene(ZombieScene *scene, GameCamera *camera){
    if(!scene->spawned || !scene->enemy.active) return;

    float deltaTime = GetFrameTime();
    Enemy *zombie = &scene->enemy;

    float target = 0.0f;

    if(scene->state == ZOMBIE_SCENE_APPROACH){
        target = 0.25f;
    }
    if(scene->state == ZOMBIE_SCENE_STARE){
        target = 0.45f;
    }
    if(scene->state == ZOMBIE_SCENE_LUNGE || scene->state == ZOMBIE_SCENE_QTE){
        target = 0.75f;
    }
    if(scene->state == ZOMBIE_SCENE_DODGE){
        target = 0.65f;
    }

    scene->vStrenght = Lerp(scene->vStrenght, target, deltaTime * 2.5f);
    scene->cameraShake = Lerp(scene->cameraShake, 0.0f, deltaTime * 5.0f);
    scene->cameraTilt = Lerp(scene->cameraTilt, 0.0f, deltaTime * 3.0f);

    switch(scene->state){
        case ZOMBIE_SCENE_WAKING:
            
            scene->timer += deltaTime;
            
            if(scene->timer >= 2.5f){
                scene->state = ZOMBIE_SCENE_REVEAL;
                scene->timer = 0.0f;
        
                playEnemyAnimation(zombie, ENEMY_IDLE);
            }
            break;
                
        case ZOMBIE_SCENE_REVEAL:                   
            scene->timer += deltaTime;
                
            if(scene->timer >= 0.25f){
                scene->state = ZOMBIE_SCENE_APPROACH;
                scene->timer = 0.0f;
                    
                playEnemyAnimation(zombie, ENEMY_RUN);
            }
            break;
                
        case ZOMBIE_SCENE_APPROACH:
            Vector3 direction = Vector3Subtract(camera->camera.position, zombie->position);
            direction.y = 0;
            float distance = Vector3Length(direction);
        
            if(distance > 4.0f){
                direction = Vector3Normalize(direction);
                zombie->position.x += direction.x * 2.5f * deltaTime;
                zombie->position.z += direction.z * 2.5f * deltaTime;
            }else{
                scene->state = ZOMBIE_SCENE_STARE;
                scene->timer = 0.0f;
                playEnemyAnimation(zombie, ENEMY_IDLE);
            }
            break;
                    
        case ZOMBIE_SCENE_STARE:
            scene->timer += deltaTime;

            if(scene->timer >= 1.4f){
                scene->state = ZOMBIE_SCENE_LUNGE;
                scene->timer = 0.0f;
                playEnemyAnimation(zombie, ENEMY_RUN);
            }
            break;

        case ZOMBIE_SCENE_LUNGE: {
            Vector3 direction = Vector3Subtract(camera->camera.position, zombie->position);
            direction.y = 0;
            float distance = Vector3Length(direction);
                    
            if(distance > 1.7f){
                direction = Vector3Normalize(direction);
                zombie->position.x += direction.x * 5.0f * deltaTime;
                zombie->position.z += direction.z * 5.0f * deltaTime;
            }else{
                scene->state = ZOMBIE_SCENE_QTE;
                scene->cameraShake = 0.12f;
                scene->cameraTilt = 4.0f;
                scene->timer = 0.0f;
                playEnemyAnimation(zombie, ENEMY_IDLE);
                }
            }
            break;
            
        case ZOMBIE_SCENE_QTE:
            if(IsKeyPressed(KEY_E)){
                scene->state = ZOMBIE_SCENE_DODGE;
                scene->timer = 0.0f;

                scene->cameraShake = 0.08f;
                scene->cameraTilt = -10.0f;

                scene->dodgeStartPosition = camera->camera.position;
                scene->dodgeStartTarget = camera->camera.target;
                
                Vector3 foward = Vector3Normalize(Vector3Subtract(camera->camera.target, camera->camera.position));
                Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, (Vector3){0.0f, 1.0f, 0.0f}));
                
                scene->dodgeEndPosition = Vector3Add(scene->dodgeStartPosition, Vector3Scale(right, 0.85f));
                scene->dodgeEndPosition.y = 1.7f;
                
                scene->dodgeEndTarget = Vector3Add(scene->dodgeStartTarget, Vector3Scale(right, 0.85f));
                scene->dodgeEndTarget.y = 2.59f;
            }
            break;
                
        case ZOMBIE_SCENE_DODGE: {
            scene->timer += deltaTime;
            
            float duration = 0.75f;
            float time = scene->timer / duration;

            if(time > 1.0f) time = 1.0f;


            float smooth = time * time * (3.0f - 2.0f * time);

            camera->camera.position = Vector3Lerp(scene->dodgeStartPosition, scene->dodgeEndPosition, smooth);
            camera->camera.target = Vector3Lerp(scene->dodgeStartTarget, scene->dodgeEndTarget, smooth);

            if(time >= 1.0f){
                
                scene->state = ZOMBIE_SCENE_RECOVER;
                scene->timer = 0.0;  
                
                scene->dodgeStartPosition = camera->camera.position;
                scene->dodgeStartTarget = camera->camera.target;
                
                scene->dodgeEndPosition = camera->camera.position;
                scene->dodgeEndPosition.y = 1.7f;
                
                scene->dodgeEndTarget = camera->camera.target;
                scene->dodgeEndTarget.y = 2.59f;
                        //animStartTarget = camera.camera.target;
                }
            }

            break;
        
        case ZOMBIE_SCENE_RECOVER: {
            scene->timer += deltaTime;

            float duration = 0.45f;
            float time = scene->timer / duration;

            if(time > 1.0f) time = 1.0f;

            float smooth = time * time * (3.0f - 2.0f * time);

            camera->camera.position = Vector3Lerp(scene->dodgeStartPosition, scene->dodgeEndPosition, smooth);
            camera->camera.target = Vector3Lerp(scene->dodgeStartTarget, scene->dodgeEndTarget, smooth);
                
            if(time >= 1.0f){
                scene->state = ZOMBIE_SCENE_AIM;
                scene->timer = 0.0f;

                scene->animTarget = camera->camera.target;

                scene->animTarget = (Vector3){
                    zombie->position.x, zombie->position.y + 1.25f, zombie->position.z};
                }
            }
            break;

        case ZOMBIE_SCENE_AIM: {
            scene->timer += deltaTime;

            float duration = 0.55f;
            float time = scene->timer / duration;

            if(time > 1.0f) time = 1.0f;

            float smooth = time * time * (3.0f - 2.0f * time);

            camera->camera.target = Vector3Lerp(scene->animStartTarget, scene->animTarget, smooth);
                    
            // if(time >= 1.0f){
            //     scene->state = ZOMBIE_SCENE_DONE;
            //     scene->timer = 0.0f;
            // }
            break;
        }

        // 
                
        case ZOMBIE_SCENE_DONE:
            break;

        default: 
            break;
    }

        if(zombie->currentAnimation == ENEMY_DEATH){
                int lastFrame = zombie->animations[ENEMY_DEATH].keyframeCount - 1;
                if(zombie->currentFrame >= lastFrame){
                    zombie->active = false;
                }
            }
            updateEnemy(zombie);
}


void handleZombieShot(ZombieScene *scene, Camera3D camera, bool fired){
    
    if(!scene->spawned || !scene->enemy.active || !fired) return;

    if(scene->state != ZOMBIE_SCENE_AIM) return;

    if(isZombieHeadHit(&scene->enemy, camera)){
        scene->state = ZOMBIE_SCENE_DONE;
        playEnemyAnimation(&scene->enemy, ENEMY_DEATH);           
        TraceLog(LOG_INFO, "tiro na cabeca");
    }else {
        TraceLog(LOG_INFO, "errasse o tiro");
    }
    
}

void drawZombieSceneUI(ZombieScene *scene){
    if(scene->state == ZOMBIE_SCENE_WAKING){
        float alpha = getEyeAlpha(scene->timer);

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, alpha));
    }

    if(scene->state == ZOMBIE_SCENE_QTE){
        float pulse = 1.0f + sinf(GetTime() * 5.0f ) * 0.06f;

        float imageSize = 72.0f * pulse;
        Rectangle source = {0, 0, (float)scene->keyETexture.width, (float)scene->keyETexture.height};
        Rectangle dest = {GetScreenWidth() / 2.0f - imageSize / 2.0f, GetScreenHeight() - 240.0f/2, imageSize, imageSize};
        DrawTexturePro(scene->keyETexture, source, dest, (Vector2){0,0}, 0.0f, WHITE);
                    
        DrawText("Dodge", GetScreenWidth() / 2 - MeasureText("Dodge", 22) /2, GetRenderHeight() - 95, 22, RAYWHITE);
    }
}

void unloadZombieScene(ZombieScene *scene){
    if(scene->spawned){
        unloadEnemy(&scene->enemy);
    }

    UnloadTexture(scene->keyETexture);
}

