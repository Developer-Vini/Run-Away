#include "./include/scenes/zombie_scene.h"
#include <math.h>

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