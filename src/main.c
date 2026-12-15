#include "../include/raylib.h"
#include "../include/camera.h"
#include "../include/world.h"
#include "../include/chunk.h"
#include "../include/weapon.h"
#include "../include/door.h"
#include "../include/dimension.h"
#include "../include/menu.h"
#include "../include/cutscene.h"
#include "../include/raymath.h"
#include "../include/darkness.h"
#include "../include/floor.h"
#include "../include/houseW.h"
#include "../include/houseEvent.h"
#include "../include/crosshair.h"
#include "../include/enemy.h"

#include <stdio.h>
#include <math.h>

typedef enum {
    GAME_STATE_MENU,
    GAME_STATE_CUTSCENE,
    GAME_STATE_PLAIYING
}GameState;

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

typedef enum {
    TRANSITION_NONE,
    TRANSITION_BLACK,
    TRANSITION_READY
} TransitionState;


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
static void keepPlayerOutWalls(GameCamera *gameCarema){
    float x = gameCarema->camera.position.x;
    float z = gameCarema->camera.position.z;
    float oldX = x;
    float oldZ = z;

    for(int i = 0; i <HOUSE_WALL_COUNT; i++){
        HouseWall wall = HouseWalls[i];

        float minX = fminf(wall.x1, wall.x2) - 0.5f;
        float maxX = fmaxf(wall.x1, wall.x2) + 0.5f;
        float minZ = fminf(wall.z1, wall.z2) - 0.5f;
        float maxZ = fmaxf(wall.z1, wall.z2) + 0.5f;

        if(x > minX && x < maxX && z > minZ && z < maxZ ){
            float toMinX = x - minX;
            float toMaxX = maxX - x;
            float toMinZ = z -minZ;
            float toMaxZ = maxZ - z;
            float closest = fminf(fminf(toMinX, toMaxX), fminf(toMinZ, toMaxZ));

            if(closest == toMinX){
                x = minX;
            }else if(closest == toMaxX){
                x = maxX;
            }else if(closest == toMinZ){
                z = minZ;
            }else{
                z = maxZ;
            }
        }
    }

    gameCarema->camera.position.x = x;
    gameCarema->camera.position.z = z;
    gameCarema->camera.target.x += x - oldX;
    gameCarema->camera.target.z += z - oldZ;
}

int main(void){

    InitWindow( 1280, 720, "Run Away");
    InitAudioDevice();
    loadTerrainTexture();
    loadTerrainShader();
    initMenu();
    initDarkness();
    //DisableCursor();
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    Texture2D keyETexture = LoadTexture("assets/images/key_e.png");
    Door door = {0};
    HouseEvent houseEvent = {0};
    static Floor houseFloor;
    Model house = LoadModel("assets/3Dmodels/free_abandoned_apartment.glb");
    Vector3 housePosition = {0.0f, 0.0f, -15.0f};
    bool houseVisible = false;
    bool houseWorldActive = false;

    GameCamera camera;
    Weapon weapon = createWeapon();
    pickUpWeapon(&weapon);

    createCamera(&camera, (Vector3){0.0f, 1.7f, 5.0f}, (Vector3){0.0f, 1.7f, 0.0f});
    initDoor(&door);

    Enemy zombie = {0};
    bool zombieSpaw = false;
    ZombieSceneState zombieScene = ZOMBIE_SCENE_INACTIVE;
    float zombieSceneTimer = 0.0f;
  
    TransitionState transitionState = TRANSITION_NONE;
    float transitionTimer = 0.0f;

    Vector3 dodgeStartPosition = {0};
    Vector3 dodgeStartTarget = {0};
    Vector3 dodgeEndPosition = {0};
    Vector3 dodgeEndTarget = {0};
    Vector3 animStartTarget = {0};
    Vector3 animTarget = {0};

    float cameraShake = 0.0f;
    float cameraTilt = 0.0f;
    float vStrenght = 0.0f;
    float qteTime = 0.0f;

    Cutscene cutscene = {0};
    initDimension();
    GameState gameState = GAME_STATE_MENU;
    bool shouldQuit = false;

    while(!WindowShouldClose() && !shouldQuit){
        if(gameState == GAME_STATE_MENU){
            MenuAction action = updateMenu();
            if(action == MENU_ACTION_PLAY){
                startCutscene(&cutscene, &camera);
                gameState = GAME_STATE_CUTSCENE;
                DisableCursor();
            }else if(action == MENU_ACTION_QUIT){
                shouldQuit = true;
            }
            BeginDrawing();
                drawMenu();
            EndDrawing();
            continue;
        }

        if(transitionState != TRANSITION_NONE){
            if(transitionState == TRANSITION_BLACK){
                transitionTimer += GetFrameTime();

                if(transitionTimer >= 1.5f){
                    transitionState = TRANSITION_READY;
                }
            }
            BeginDrawing();
                ClearBackground(BLACK);
            EndDrawing();
            
            continue;
        }

        if(IsKeyPressed(KEY_ESCAPE)){
            gameState = GAME_STATE_MENU;
            EnableCursor();
            continue;
        }

        if(gameState == GAME_STATE_CUTSCENE){
            bool finished = updateCutscene(&cutscene, &camera);

            if(!houseVisible){                
                updateWorld(camera.camera.position);
                updateTerrainShader(camera.camera.position, camera.camera.target);
            }
            BeginDrawing();
                ClearBackground((Color){10, 14, 17, 255});
            
                initCamera(&camera);
                    if(!houseWorldActive){
                        drawWorld();
                        drawDoor(&door);
                    }
                    if(houseVisible){
                        DrawModel(house, housePosition, 1.0f, WHITE);
                    }
    
                    if(houseWorldActive){
                        drawFloor(houseFloor);
                    }
                finishCamera();


                if(houseWorldActive){
                    drawDarkness();
                }
                
                drawCutscene(&cutscene);
            EndDrawing();
            if(finished){
                gameState = GAME_STATE_PLAIYING;

                if(houseWorldActive){
                    startHouseEvent(&houseEvent, &camera, &weapon);
                }
            }

            continue;
        }

        bool zombieLock = zombieScene == ZOMBIE_SCENE_WAKING || zombieScene == ZOMBIE_SCENE_STARE || zombieScene == ZOMBIE_SCENE_LUNGE || zombieScene == ZOMBIE_SCENE_RECOVER || zombieScene == ZOMBIE_SCENE_AIM || zombieScene == ZOMBIE_SCENE_DODGE|| zombieScene == ZOMBIE_SCENE_QTE || zombieScene == ZOMBIE_SCENE_APPROACH || zombieScene == ZOMBIE_SCENE_ATTACK;
        bool eventLock = houseEventLocks(&houseEvent);
        if(!eventLock && !zombieLock) {
            updateCamera(&camera);
        }
        bool requestDimesionChange = updateHouseEvent(&houseEvent, &camera, &weapon);
        if(requestDimesionChange){
            changeDimension();
        }
        if(houseWorldActive && !eventLock){
            keepPlayerOutWalls(&camera);
        }
        if(!houseWorldActive && zombieScene == ZOMBIE_SCENE_INACTIVE){
            snapCameraToGround(&camera, 1.7f);
        }
        updateDimension();
        if(didDimensionJustChanged()){
            resetWorld();
            
            Vector3 spaw = (getCurrentDimension() == INFECTED_DIMENSION) ? (Vector3){0.0f, 1.7f, 0.0f} : (Vector3){0.0f, 1.7f, -26.0f};
            camera.camera.position = spaw;
            camera.camera.target = (Vector3){
                spaw.x, spaw.y, spaw.z + 1.0f
            };

            if(getCurrentDimension() == INFECTED_DIMENSION && !zombieSpaw){
                zombie = createEnemy((Vector3){0.0f, 0.0f, 8.0f});
                playEnemyAnimation(&zombie, ENEMY_IDLE);
                zombieSpaw = zombie.active;

                camera.camera.position.y = 0.35f;
                camera.camera.target = (Vector3){spaw.x, 1.24f, spaw.z + 1.0f};

                if(zombieSpaw){
                    zombieScene = ZOMBIE_SCENE_WAKING;
                    zombieSceneTimer = 0.0f;
                }
                houseWorldActive = false;
                houseVisible = false;
                finihHouseEvent(&houseEvent, &weapon);
            }
        }
        if(!houseWorldActive){
            updateWorld(camera.camera.position);
            updateTerrainShader(camera.camera.position, camera.camera.target);
        }
        if(!houseWorldActive && updateDoor(&door, camera.camera.position)){
            housePosition = (Vector3){
               0.0f,0.0f,0.0f
            };
            
            houseFloor = createFloor(housePosition.x, housePosition.y - 0.1f, housePosition.z, 70.0f, 70.0f, BLACK);

            houseVisible = true;
            houseWorldActive = true;

            camera.camera.position = (Vector3){
                -12.0f, 1.7f, -7.0f
            };
            camera.camera.target = (Vector3){
                -11.0f, 1.7f, -7.0f
            };

            startDoorCutscene(&cutscene, &camera);
            gameState = GAME_STATE_CUTSCENE;
        }
        updateWeapon(&weapon);
        updateWeaponAnimation(&weapon);
        if(zombieSpaw && zombie.active){
            float deltaTime = GetFrameTime();

            float target = 0.0f;

            if(zombieScene == ZOMBIE_SCENE_APPROACH){
                target = 0.25f;
            }
            if(zombieScene == ZOMBIE_SCENE_STARE){
                target = 0.45f;
            }
            if(zombieScene == ZOMBIE_SCENE_LUNGE || zombieScene == ZOMBIE_SCENE_QTE){
                target = 0.75f;
            }
            if(zombieScene == ZOMBIE_SCENE_DODGE){
                target = 0.65f;
            }
            vStrenght = Lerp(vStrenght, target, deltaTime * 2.5f);
            cameraShake = Lerp(cameraShake, 0.0f, deltaTime * 5.0f);
            cameraTilt = Lerp(cameraTilt, 0.0f, deltaTime * 3.0f);

            switch(zombieScene){
                case ZOMBIE_SCENE_WAKING:
                    zombieSceneTimer += deltaTime;
                    if(zombieSceneTimer >= 2.5f){
                        zombieScene = ZOMBIE_SCENE_REVEAL;
                        zombieSceneTimer = 0.0f;
        
                        playEnemyAnimation(&zombie, ENEMY_IDLE);
                    }
                break;
                
                case ZOMBIE_SCENE_REVEAL:                   
                    zombieSceneTimer += deltaTime;
                    if(zombieSceneTimer >= 0.25f){
                        zombieScene = ZOMBIE_SCENE_APPROACH;
                        zombieSceneTimer = 0.0f;
                        playEnemyAnimation(&zombie, ENEMY_RUN);
                    }
                break;
                
                case ZOMBIE_SCENE_APPROACH:
                    Vector3 direction = Vector3Subtract(camera.camera.position, zombie.position);
                    direction.y = 0;
                    float distance = Vector3Length(direction);
        
                    if(distance > 4.0f){
                        direction = Vector3Normalize(direction);
                        zombie.position.x += direction.x * 2.5f * deltaTime;
                        zombie.position.z += direction.z * 2.5f * deltaTime;
                    }else{
                        zombieScene = ZOMBIE_SCENE_STARE;
                        zombieSceneTimer = 0.0f;
                        playEnemyAnimation(&zombie, ENEMY_IDLE);
                    }
                break;
                    
                case ZOMBIE_SCENE_STARE:
                    zombieSceneTimer += deltaTime;

                    if(zombieSceneTimer >= 1.4f){
                        zombieScene = ZOMBIE_SCENE_LUNGE;
                        zombieSceneTimer = 0.0f;
                        playEnemyAnimation(&zombie, ENEMY_RUN);
                    }
                break;

                case ZOMBIE_SCENE_LUNGE: {
                    Vector3 direction = Vector3Subtract(camera.camera.position, zombie.position);
                    direction.y = 0;
                    float distance = Vector3Length(direction);
                    
                    if(distance > 1.7f){
                        direction = Vector3Normalize(direction);
                        zombie.position.x += direction.x * 5.0f * deltaTime;
                        zombie.position.z += direction.z * 5.0f * deltaTime;
                    }else{
                        zombieScene = ZOMBIE_SCENE_QTE;
                        cameraShake = 0.12f;
                        cameraTilt = 4.0f;
                        zombieSceneTimer = 0.0f;
                        playEnemyAnimation(&zombie, ENEMY_IDLE);
                    }
                }
                break;
            
                case ZOMBIE_SCENE_QTE:
                    qteTime += deltaTime;
                    if(IsKeyPressed(KEY_E)){
                        zombieScene = ZOMBIE_SCENE_DODGE;
                        zombieSceneTimer = 0.0f;

                        cameraShake = 0.08f;
                        cameraTilt = -10.0f;

                        dodgeStartPosition = camera.camera.position;
                        dodgeStartTarget = camera.camera.target;
                        
                        Vector3 foward = Vector3Normalize(Vector3Subtract(camera.camera.target, camera.camera.position));
                        Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, (Vector3){0.0f, 1.0f, 0.0f}));

                        dodgeEndPosition = Vector3Add(dodgeStartPosition, Vector3Scale(right, 0.85f));
                        dodgeEndPosition.y = 1.7f;

                        dodgeEndTarget = Vector3Add(dodgeStartTarget, Vector3Scale(right, 0.85f));
                        dodgeEndTarget.y = 2.59f;
                    }
                break;
                
                case ZOMBIE_SCENE_DODGE: {
                    zombieSceneTimer += deltaTime;
                    float duration = 0.75f;

                    float time = zombieSceneTimer / duration;

                    if(time > 1.0f){
                        time = 1.0f;
                    }

                    float smooth = time * time * (3.0f - 2.0f * time);

                    camera.camera.position = Vector3Lerp(dodgeStartPosition, dodgeEndPosition, smooth);
                    camera.camera.target = Vector3Lerp(dodgeStartTarget, dodgeEndTarget, smooth);

                    if(time >= 1.0f){
                        zombieScene = ZOMBIE_SCENE_RECOVER;
                        zombieSceneTimer = 0.0f;

                        dodgeStartPosition = camera.camera.position;
                        dodgeStartTarget = camera.camera.target;
                        dodgeEndPosition = camera.camera.position;
                        dodgeEndPosition.y = 1.7f;
                        dodgeEndTarget = camera.camera.target;
                        dodgeEndTarget.y = 2.59f;

                        //animStartTarget = camera.camera.target;
                    }
                }

                break;

                case ZOMBIE_SCENE_RECOVER: {
                    zombieSceneTimer += deltaTime;

                    float duration = 0.45;
                    float time = zombieSceneTimer / duration;

                    if(time > 1.0f){
                        time = 1.0f;
                    }

                    float smooth = time * time * (3.0f - 2.0f * time);

                    camera.camera.position = Vector3Lerp(dodgeStartPosition, dodgeEndPosition, smooth);
                    camera.camera.target = Vector3Lerp(dodgeStartTarget, dodgeEndTarget, smooth);
                
                    if(time >= 1.0f){
                        zombieScene = ZOMBIE_SCENE_AIM;
                        zombieSceneTimer = 0.0f;

                        animStartTarget = camera.camera.target;

                        animTarget = (Vector3){
                            zombie.position.x, zombie.position.y + 1.25f, zombie.position.z};
                    }
                }
                break;

                case ZOMBIE_SCENE_AIM: {
                    zombieSceneTimer += deltaTime;

                    float duration = 0.55f;
                    float time = zombieSceneTimer / duration;

                    if(time > 1.0f){
                        time = 1.0f;
                    }

                    float smooth = time * time * (3.0f - 2.0f * time);

                    camera.camera.target = Vector3Lerp(animStartTarget, animTarget, smooth);
                    
                    if(time >= 1.0f){
                        zombieScene = ZOMBIE_SCENE_DONE;
                        zombieSceneTimer = 0.0f;
                    }
                    break;
                }
                
                case ZOMBIE_SCENE_DONE:
                case ZOMBIE_SCENE_INACTIVE:
                case ZOMBIE_SCENE_ATTACK:
                    break;
            }

            
            if(zombie.currentAnimation == ENEMY_DEATH){
                int lastFrame = zombie.animations[ENEMY_DEATH].keyframeCount - 1;
                if(zombie.currentFrame >= lastFrame){
                    zombie.active = false;
                }
            }
            updateEnemy(&zombie);
        }
        if(zombieSpaw && !zombie.active && zombieScene == ZOMBIE_SCENE_DONE && transitionState == TRANSITION_NONE){
            transitionState = TRANSITION_BLACK;
            transitionTimer = 0.0f;
        }

        bool dFire = false;
        bool canFire = !zombieSpaw || zombieScene == ZOMBIE_SCENE_AIM || zombieScene == ZOMBIE_SCENE_DONE || zombieScene == ZOMBIE_SCENE_INACTIVE;
        if(canFire){
            dFire = updateWeaponFiring(&weapon);
        }
        if(zombieSpaw && zombie.active && dFire){
            if(zombieScene == ZOMBIE_SCENE_AIM || zombieScene == ZOMBIE_SCENE_DONE){
                if(isZombieHeadHit(&zombie, camera.camera)){
                    zombieScene = ZOMBIE_SCENE_DONE;
                    playEnemyAnimation(&zombie, ENEMY_DEATH);
                    
                    TraceLog(LOG_INFO, "tiro na cabeca");
                }else{
                    TraceLog(LOG_INFO, "errasse o tiro");
                }
            }
        }
        
        bool moving = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);
        BeginDrawing();
            ClearBackground((Color){10, 14, 17, 255});
            
            GameCamera renderCamera = camera;

            Vector3 foward = Vector3Normalize(Vector3Subtract(renderCamera.camera.target, renderCamera.camera.position));
            Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, (Vector3){0, 1, 0}));

            float shakeX = sinf(GetTime() * 47.0f) * cameraShake;
            float shakeY = cosf(GetTime() * 64.0f) * cameraShake * 0.6f;

            Vector3 shakeOffset = Vector3Add(Vector3Scale(right, shakeX), (Vector3){0, shakeY, 0});
            renderCamera.camera.target = Vector3Add(renderCamera.camera.target, shakeOffset);
            renderCamera.camera.position = Vector3Add(renderCamera.camera.position, shakeOffset);

            renderCamera.camera.up = Vector3RotateByAxisAngle(renderCamera.camera.up, foward, cameraTilt * DEG2RAD);

            initCamera(&renderCamera);
            if(!houseWorldActive){
                drawWorld();
                drawDoor(&door);
            }
            if(houseVisible){
                DrawModel(house, housePosition, 1.0f, WHITE);//(Color){150, 135, 115, 255});
            }
            if(houseWorldActive){
                drawFloor(houseFloor);
            }
            drawWeapon(&weapon, renderCamera.camera);
            drawWeaponEffects(&weapon, renderCamera.camera);
            if(zombieSpaw && zombie.active && zombieScene != ZOMBIE_SCENE_WAKING && zombieScene != ZOMBIE_SCENE_INACTIVE){
                drawEnemy(&zombie);
            }

            finishCamera();

            if(vStrenght > 0.01f){
                int alpha = vStrenght * 0.65f;
            
                DrawRectangleGradientV(0, 0, GetScreenWidth(), 110, Fade(BLACK, alpha), Fade(BLACK, 0.0f));
                DrawRectangleGradientV(0, GetScreenHeight() - 110, GetScreenWidth(), 110, Fade(BLACK, 0.0f), Fade(BLACK, alpha));
                DrawRectangleGradientH(0, 0, 110, GetScreenHeight(), Fade(BLACK, alpha), Fade(BLACK, 0.0f));
                DrawRectangleGradientH(GetScreenWidth() - 110, 0, 110, GetScreenHeight(), Fade(BLACK, alpha / 0.0f), Fade(BLACK, 255.0f));
            
            }

                if(zombieScene == ZOMBIE_SCENE_WAKING){
                    float alpha = getEyeAlpha(zombieSceneTimer);
                    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, alpha));
                } 
                if(zombieScene == ZOMBIE_SCENE_QTE){
                    float pulse = 1.0f + sinf(GetTime() * 5.0f ) * 0.06f;

                    float imageSize = 72.0f * pulse;
                    Rectangle source = {0, 0, (float)keyETexture.width, (float)keyETexture.height};
                    Rectangle dest = {GetScreenWidth() / 2.0f - imageSize / 2.0f, GetScreenHeight() - 240.0f/2, imageSize, imageSize};
                    DrawTexturePro(keyETexture, source, dest, (Vector2){0,0}, 0.0f, WHITE);
                    
                    DrawText("Dodge", GetScreenWidth() / 2 - MeasureText("Dodge", 22) /2, GetRenderHeight() - 95, 22, RAYWHITE);
                }
                if(weapon.hasWeapon && zombieScene != ZOMBIE_SCENE_QTE && zombieScene != ZOMBIE_SCENE_DODGE && zombieScene != ZOMBIE_SCENE_RECOVER){
                    drawCrosshair(moving, dFire);

                }
                if(houseWorldActive){
                    drawDarkness();
                }
                if(weapon.hasWeapon){
                    DrawText(TextFormat("%d / %d", weapon.magazineAmmo, weapon.reserveAmmo), GetScreenWidth() - 120, GetScreenHeight() - 26, 30, RAYWHITE);
                }
                DrawFPS(10,10);
                if(door.canInteract){
                    DrawText(door.isUnlocked ? "[F] Open" : "Locked", 20, 60, 23, YELLOW);
                }
                drawDimensionTransition();
                drawHouseEvent(&houseEvent);
        EndDrawing();
    }

    unloadWeapon(&weapon);
    unloadWorld();
    unloadTerrainShader();
    unloadTerrainTexture();
    if(zombieSpaw){
        unloadEnemy(&zombie);
    }
    UnloadTexture(keyETexture);
    unloadDarkness();
    unloadMenu();
    UnloadModel(house);
    unloadDoor(&door);
    CloseWindow();
    return 0;

}
