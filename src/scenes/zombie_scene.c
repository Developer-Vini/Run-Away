#include "./include/scenes/zombie_scene.h"
#include <math.h>

void initZombieScene(ZombieScene *scene){
    *scene = (ZombieScene){0};

    scene->state = ZOMBIE_SCENE_INACTIVE;
    scene->keyETexture = LoadTexture("assets/images/key_e.png");
}
