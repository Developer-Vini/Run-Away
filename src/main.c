#include "../include/raylib.h"
#include "../include/camera.h"
#include "../include/world.h"
#include "../include/chunk.h"
#include "../include/weapon.h"
#include "../include/door.h"
#include "../include/dimension.h"
#include "../include/collision.h"
#include "../include/menu.h"
#include "../include/cutscene.h"
#include "../include/raymath.h"
#include "../include/darkness.h"
#include "../include/floor.h"
#include "../include/houseW.h"
#include "../include/houseEvent.h"
#include "../include/crosshair.h"
#include "../include/scenes/zombie_scene.h"
#include "../include/wakeup.h"

#include <stdio.h>
#include <math.h> 
typedef enum {
    GAME_STATE_MENU,
    GAME_STATE_CUTSCENE,
    GAME_STATE_PLAIYING
}GameState;



typedef enum {
    TRANSITION_NONE,
    TRANSITION_BLACK,
    TRANSITION_READY
} TransitionState;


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

    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    Door door = {0};
    HouseEvent houseEvent = {0};
    static Floor houseFloor;

    // TraceLog(LOG_INFO, "diretorio: %s", GetWorkingDirectory());

    // if(FileExists("asetes/3Dmodels/abandoned_mansion_bedroom.glb")){
    //     TraceLog(LOG_INFO, "encontrado");
    // }else {
    //     TraceLog(LOG_ERROR, "nao encontrado");
    // }

    Model house = LoadModel("assets/3Dmodels/free_abandoned_apartment.glb");
    Model bedroom = LoadModel("assets/3Dmodels/abandoned_mansion_bedroom.glb");

    //BoundingBox bedCollider = GetMeshBoundingBox(bedroom.meshes[3]);

    CollisionSystem bedroomCollision = {0};

    // if(bedroom.meshCount == 0){
    //     TraceLog(LOG_ERROR, "erro ao carregar o modeelo da casa");
    // }else{
    //     TraceLog(LOG_INFO, "modelo guardado");
    // }

    int collisionMeshes[] = {3};

    int count = sizeof(collisionMeshes) / sizeof(collisionMeshes[0]);

    for (int i = 0; i < count; i++){
        addCollider(&bedroomCollision, GetMeshBoundingBox(bedroom.meshes[collisionMeshes[i]]));
    }

    // BoundingBox bedBox = GetMeshBoundingBox(bedroom.meshes[3]);
    // printf("CAMA MIN: %.2f %.2f %.2f\n", bedBox.min.x, bedBox.min.y, bedBox.min.z);
    // printf("CAMA Max: %.2f %.2f %.2f\n", bedBox.max.x, bedBox.max.y, bedBox.max.z);
    
    // addCollider(&bedroomCollision, GetMeshBoundingBox(bedroom.meshes[16]));
    // addCollider(&bedroomCollision, GetMeshBoundingBox(bedroom.meshes[6]));
    //printf("meshes da casona: %d\n", bedroom.meshCount);
    //printf("materiais da casona: %d\n", bedroom.materialCount);

    bool bedroomActive = false;
    // bool wakeSceneActive = false;
    // float wakeTimer = 0.0f;

    WakeUpCutscene wakeCutscene = {0};

    Vector3 housePosition = {0.0f, 0.0f, -15.0f};
    bool houseVisible = false;
    bool houseWorldActive = false;

    GameCamera camera;
    Weapon weapon = createWeapon();
    pickUpWeapon(&weapon);

    createCamera(&camera, (Vector3){0.0f, 1.7f, 5.0f}, (Vector3){0.0f, 1.7f, 0.0f});
    initDoor(&door);
    
    ZombieScene zombieScene;
    initZombieScene(&zombieScene);
  
    TransitionState transitionState = TRANSITION_NONE;
    float transitionTimer = 0.0f;

    Cutscene cutscene = {0};
    initDimension();
    GameState gameState = GAME_STATE_MENU;
    bool shouldQuit = false;    

    // bedroomActive = true;
    // gameState = GAME_STATE_PLAIYING;

    // camera.camera.position = (Vector3){-12.66f, 1.15f, -21.60f};
    // camera.camera.target = (Vector3){-12.78f, 50.51f, -14.63f};

    // startWakeUpCutscene(&wakeCutscene, &camera);

    // DisableCursor();

    int selectedMesh = 0;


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
            transitionTimer += GetFrameTime();
            // if(transitionState == TRANSITION_BLACK){
            //     transitionTimer += GetFrameTime();

            //     if(transitionTimer >= 1.5f){
            //         transitionState = TRANSITION_READY;
            //     }
            // }

            if(transitionTimer >= 1.5f){
                bedroomActive = true;
                houseWorldActive = false;
                houseVisible = false;
    
                camera.camera.position = (Vector3){-12.66f, 1.15f, -21.60f};
                camera.camera.target = (Vector3){-12.78f, 50.51f, -14.63f};
                camera.camera.up = (Vector3){0.0f, 1.0f, 0.0f};
            
            
                zombieScene.cameraShake = 0.0f;
                zombieScene.cameraTilt = 0.0f;
                zombieScene.vStrenght = 0.0f;

                startWakeUpCutscene(&wakeCutscene, &camera);
                transitionState = TRANSITION_NONE;
                continue;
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

        bool zombieLock = zombieSceneLocksPlayer(&zombieScene);
        bool eventLock = houseEventLocks(&houseEvent);


        Vector3 oldPosition = camera.camera.position;

        // if(bedroomActive && wakeCutscene.active){
        //     updateWakeUpCutscene(&wakeCutscene, &camera);
        // }else if(bedroomActive){
        //     updateCamera(&camera);
        // }

        if(bedroomActive && wakeCutscene.active){
            updateWakeUpCutscene(&wakeCutscene, &camera);
        }else if(bedroomActive){
            updateCamera(&camera);
            updateCollisions(&bedroomCollision, &camera, oldPosition);
        }else if(!eventLock && !zombieLock){
            updateCamera(&camera);
        }

        // Vector3 PC = camera.camera.position;
        // Vector3 oldCenter = oldPosition;
        // PC.y -= 0.60f;

        // bool bed = CheckCollisionBoxSphere(bedCollider, PC, 0.30f);

        // if(bedroomActive && !wakeCutscene.active){
        //     Vector3 correction = Vector3Subtract(oldPosition, camera.camera.position);

        //     camera.camera.position = oldPosition;

        //     camera.camera.target = Vector3Add(camera.camera.target, correction);
        // }

        // if(!eventLock && !zombieLock) {
        //     updateCamera(&camera);
        // }
        bool requestDimesionChange = updateHouseEvent(&houseEvent, &camera, &weapon);
        if(requestDimesionChange){
            changeDimension();
        }
        if(houseWorldActive && !eventLock){
            keepPlayerOutWalls(&camera);
        }
        if(!houseWorldActive && !bedroomActive && zombieScene.state == ZOMBIE_SCENE_INACTIVE){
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

            if(getCurrentDimension() == INFECTED_DIMENSION && !zombieScene.spawned){
                
                spawZombieScene(&zombieScene, (Vector3){0.0f, 0.0f, 8.0f});

                camera.camera.position.y = 0.35f;
                camera.camera.target = (Vector3){spaw.x, 1.24f, spaw.z + 1.0f};
                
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
        updateZombieScene(&zombieScene, &camera);

        if(!bedroomActive && zombieScene.spawned && !zombieScene.enemy.active && zombieScene.state == ZOMBIE_SCENE_DONE && transitionState == TRANSITION_NONE){
            transitionState = TRANSITION_BLACK;
            transitionTimer = 0.0f;
        }
        bool dFire = false;

        if(zombieSceneCanFire(&zombieScene)){
            dFire = updateWeaponFiring(&weapon);
        }

        handleZombieShot(&zombieScene, camera.camera, dFire);
        
        bool moving = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);
        
        if (IsKeyPressed(KEY_RIGHT)){
            selectedMesh++;
        }
        if(IsKeyPressed(KEY_LEFT)){
            selectedMesh--;
        }
        if(selectedMesh >= bedroom.meshCount){
            selectedMesh = 0;
        }
        if(selectedMesh < 0){
            selectedMesh = bedroom.meshCount - 1;
        }
        
        
        
        BeginDrawing();
            ClearBackground((Color){10, 14, 17, 255});

            GameCamera renderCamera = camera;

            Vector3 foward = Vector3Normalize(Vector3Subtract(renderCamera.camera.target, renderCamera.camera.position));
            Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, (Vector3){0, 1, 0}));

            float shakeX = sinf(GetTime() * 47.0f) * zombieScene.cameraShake;
            float shakeY = cosf(GetTime() * 64.0f) * zombieScene.cameraShake * 0.6f;

            Vector3 shakeOffset = Vector3Add(Vector3Scale(right, shakeX), (Vector3){0, shakeY, 0});
            renderCamera.camera.target = Vector3Add(renderCamera.camera.target, shakeOffset);
            renderCamera.camera.position = Vector3Add(renderCamera.camera.position, shakeOffset);

            renderCamera.camera.up = Vector3RotateByAxisAngle(renderCamera.camera.up, foward, zombieScene.cameraTilt * DEG2RAD);

            initCamera(&renderCamera);

            if(bedroomActive){
                DrawModel(bedroom, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
                
                
                // for (int i = 0; i < bedroom.meshCount; i++){
                //     BoundingBox box = GetMeshBoundingBox(bedroom.meshes[i]);
                //     DrawBoundingBox(box, RED);
                //     // DrawSphere(box.min, 0.1f, YELLOW);
                //     // DrawSphere(box.max, 0.1f, GREEN);
                // }

                BoundingBox box = GetMeshBoundingBox(bedroom.meshes[selectedMesh]);

                DrawBoundingBox(box, RED);
                // DrawSphereWires(PC, 0.30, 12, 12, GREEN);
                drawColliders(&bedroomCollision);
            }else {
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
                drawWeapon(&weapon, renderCamera.camera);
                drawWeaponEffects(&weapon, renderCamera.camera);
                drawZombieScene(&zombieScene);
            }


            finishCamera();

            DrawText(TextFormat("Mesh: %d / %d", selectedMesh, bedroom.meshCount - 1), 10, 40, 20, YELLOW);
            // DrawText(bed ? "COLISAO: SIM" : "COLISAO: NAO", 10, 70, 20, bed ? RED : GREEN);
            // drawCameraEditor(&camera);

            drawZombieSceneUI(&zombieScene);
            drawWakeUpCutscene(&wakeCutscene);

            if(zombieScene.vStrenght > 0.01f){
                int alpha = zombieScene.vStrenght * 0.65f;
            
                DrawRectangleGradientV(0, 0, GetScreenWidth(), 110, Fade(BLACK, alpha), Fade(BLACK, 0.0f));
                DrawRectangleGradientV(0, GetScreenHeight() - 110, GetScreenWidth(), 110, Fade(BLACK, 0.0f), Fade(BLACK, alpha));
                DrawRectangleGradientH(0, 0, 110, GetScreenHeight(), Fade(BLACK, alpha), Fade(BLACK, 0.0f));
                DrawRectangleGradientH(GetScreenWidth() - 110, 0, 110, GetScreenHeight(), Fade(BLACK, alpha / 0.0f), Fade(BLACK, 255.0f));
            
            }

                if(weapon.hasWeapon && zombieScene.state != ZOMBIE_SCENE_QTE && zombieScene.state != ZOMBIE_SCENE_DODGE && zombieScene.state != ZOMBIE_SCENE_RECOVER){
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
    unloadZombieScene(&zombieScene);
    unloadDarkness();
    UnloadModel(bedroom);
    unloadMenu();
    UnloadModel(house);
    unloadDoor(&door);
    CloseWindow();
    return 0;

}
