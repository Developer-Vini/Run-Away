#ifndef ZOMBIE_SCENE_H
#define ZOMBIE_SCENE_H

#include "./include/camera.h"
#include "./include/raylib.h"
#include "./include/weapon.h"
#include "./include/enemy.h"

typedef enum {
    ZOMBIE_SCENE_INACTIVE,
    ZOMBIE_SCENE_WAKING,
    ZOMBIE_SCENE_APPROACH,
    ZOMBIE_SCENE_STARE,
    ZOMBIE_SCENE_LUNGE,
    ZOMBIE_SCENE_RECOVER,
    ZOMBIE_SCENE_ATTACK,
    ZOMBIE_SCENE_DONE,
    ZOMBIE_SCENE_REVEAL,
    ZOMBIE_SCENE_QTE, 
    ZOMBIE_SCENE_DODGE,
    ZOMBIE_SCENE_AIM
} ZombieSceneState;

typedef struct {
    Enemy enemy;
    bool spawned;

    ZombieSceneState state;
    float timer;

    float cameraShake;
    float cameraTilt;
    float vStrenght;

    Vector3 dodgeStartPosition;
    Vector3 dodgeStartTarget;
    Vector3 dodgeEndPosition;
    Vector3 dodgeEndTarget;
    Vector3 animStartTarget;
    Vector3 animTarget;

    Texture2D keyETexture;
    /* data */
} ZombieScene;

void initZombieScene(ZombieScene *scene);
void spawZombieScene(ZombieScene *scene, Vector3 position);
void updateZombieScene(ZombieScene *scene, GameCamera *camera);
bool zombieSceneLocksPlayer(ZombieScene *scene); 
bool zombieSceneCanFire(ZombieScene *scene);
void drawZombieSceneUI(ZombieScene *scene);
void unloadZombieScene(ZombieScene *scene);
void handleZombieShot(ZombieScene *scene, Camera3D camera, bool fired);
void drawZombieScene(ZombieScene *scene);
#endif
