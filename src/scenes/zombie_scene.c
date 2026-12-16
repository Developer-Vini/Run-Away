#include "./include/scenes/zombie_scene.h"
#include <math.h>

static bool isZombieHeadHit(Enemy *zombie, Camera3D camera){
    if(!zombie->active) return false;

    Vector3 headPosition = { zombie->position.x, zombie->position.y + 1.40, zombie->position.z};
    Vector3 foward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    Vector3 toZombie = Vector3Subtract(headPosition, camera.position);
    float distance = Vector3Length(toZombie);

    if(distance <= 0.0f) return false;

    Vector3 direction = Vector3Scale(toZombie, 1.0f / distance);
    float alignment = Vector3DotProduct(foward, direction);

    return alignment >= 0.955f;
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

void handleZombieShot(ZombieScene *scene, Camera3D camera, bool fired){
    
    if(!scene->spawned || !scene->enemy.active || !fired) return;

    if(scene->state != ZOMBIE_SCENE_AIM || scene->state == ZOMBIE_SCENE_DONE) return;

    if(isZombieHeadHit(&scene->enemy, camera)){
        scene->state = ZOMBIE_SCENE_DONE;
        playEnemyAnimation(&scene->enemy, ENEMY_DEATH);           
        TraceLog(LOG_INFO, "tiro na cabeca");
    }else {
        TraceLog(LOG_INFO, "errasse o tiro");
    }
    
}
// 