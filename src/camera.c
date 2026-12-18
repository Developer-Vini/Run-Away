#include "../include/camera.h"
#include "../include/chunk.h"
#include <stdio.h>

void createCamera(GameCamera *GC, Vector3 position, Vector3 target){
    int fovy = 45.0f;
    int projection = CAMERA_PERSPECTIVE;
    int mode = CAMERA_FIRST_PERSON;

    GC->camera.position = position;
    GC->camera.target = target;
    GC->camera.up = (Vector3){0.0f, 1.0f, 0.0f};

    GC->camera.fovy = fovy;
    GC->camera.projection = projection;


    GC->cameraMode = mode;

    GC->editorActive = false;
    GC->editorSpeed = 4.0f;
    GC->mouseSensitivity = 0.003f;

}

void updateCamera(GameCamera *UCG){
    if(IsKeyPressed(KEY_F9)){
        UCG->editorActive = !UCG->editorActive;

        if(UCG->editorActive){
            DisableCursor();
        }else{
            EnableCursor();
        }

        fflush(stdout);
    }

    if (UCG->editorActive){
        updateCameraEditor(UCG);
        return;    
    }

    UpdateCamera(&UCG->camera, UCG->cameraMode);
}

void initCamera(GameCamera *IGC){
    BeginMode3D(IGC->camera);
}

void updateCameraEditor(GameCamera *GC){

    if(!GC->editorActive) return;


    // if(IsKeyPressed(KEY_F5)){
    //     TraceLog(LOG_INFO, "f5 pressionado");
    // }

    Vector3 foward = Vector3Subtract(GC->camera.target, GC->camera.position);
    foward = Vector3Normalize(foward);

    Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, GC->camera.up));
    
    Vector3 movement = {0};


    if(IsKeyDown(KEY_W)){
        movement = Vector3Add(movement, foward);
    }
    if(IsKeyDown(KEY_S)){
        movement = Vector3Subtract(movement, foward);
    }
    if(IsKeyDown(KEY_D)){
        movement = Vector3Add(movement, right);
    }
    if(IsKeyDown(KEY_A)){
        movement = Vector3Subtract(movement, right);
    }

    if(IsKeyDown(KEY_SPACE)){
        movement.y += 1.0f;
    }
    if(IsKeyDown(KEY_LEFT_CONTROL)){
        movement.y -= 1.0f;
    }


    if(Vector3Length(movement) > 0.0f){
        movement = Vector3Normalize(movement);
        movement = Vector3Scale(movement, GC->editorSpeed * GetFrameTime());

        GC->camera.position = Vector3Add(GC->camera.position, movement);
        GC->camera.target = Vector3Add(GC->camera.target, movement);
    }

    Vector2 mouse = GetMouseDelta();

    Vector3 view = Vector3Subtract(GC->camera.target, GC->camera.position);

    float distance = Vector3Length(view);

    float yaw = atan2f(view.x, view.z);
    float pitch = -asinf(view.y / distance);

    yaw -= mouse.x * GC->mouseSensitivity;
    pitch += mouse.y * GC->mouseSensitivity;

    if(pitch > 1.5f){
        pitch = 1.5f;
    }
    if(pitch < -1.5f){
        pitch = -1.5f;
    }

    Vector3 direction = {
        sinf(yaw) * cosf(pitch), -sinf(pitch), cosf(yaw) * cosf(pitch)
    };

    GC->camera.target = Vector3Add(GC->camera.position, Vector3Scale(direction, distance));

    if(IsKeyDown(KEY_LEFT_SHIFT)){
        GC->editorSpeed = 10.0f;
    }else{
        GC->editorSpeed = 4.0f;
    }


    if(IsKeyPressed(KEY_F5)){
        printf("posicao = (Vector3){%.2ff, %.2ff, %.2ff};\n", GC->camera.position.x, GC->camera.position.y, GC->camera.position.z);
        printf("target = (Vector3){%.2ff, %.2ff, %.2ff};\n", GC->camera.target.x, GC->camera.target.y, GC->camera.target.z);
    }
}

void finishCamera(void){
    EndMode3D();
}

void snapCameraToGround(GameCamera *GC, float eyeH){
    float groundH = getTerrainH(GC->camera.position.x, GC->camera.position.z);
    float newY = groundH + eyeH;

    float diference = newY - GC->camera.position.y;
    GC->camera.position.y += diference;
    GC->camera.target.y += diference;
}

void drawCameraEditor(GameCamera *GC){
    if(!GC->editorActive) return;

    DrawRectangle(10, 10, 300, 200, (Color){0, 0, 0, 190});

    DrawText(TextFormat("X: %.2f", GC->camera.position.x), 20, 50, 18, WHITE);
    DrawText(TextFormat("Y: %.2f", GC->camera.position.y), 20, 75, 18, WHITE);
    DrawText(TextFormat("Z: %.2f", GC->camera.position.z), 20, 100, 18, WHITE);
}

// void testERotate(){
//         float deltaTime = GetFrameTime();

//         Vector3 foward = Vector3Subtract(UCG->camera.target, UCG->camera.position);
    
//         foward.y = 0.0f;
//         foward = Vector3Normalize(foward);
    
//         Vector3 right = Vector3Normalize(Vector3CrossProduct(foward, UCG->camera.up));
//         Vector3 mov = {0};
    
//         if(IsKeyDown(KEY_W)){
//             mov = Vector3Add(mov, foward);
//         }
//         if(IsKeyDown(KEY_S)){
//             mov = Vector3Subtract(mov, foward);
//         }
//         if(IsKeyDown(KEY_D)){
//             mov = Vector3Add(mov, right);
//         }
//         if(IsKeyDown(KEY_A)){
//             mov = Vector3Subtract(mov, right);
//         }
    
//         if(Vector3Length(mov) > 0.0f){
//             mov = Vector3Normalize(mov);
//             mov = Vector3Scale(mov, UCG->moviSpeed * deltaTime);
        
//             UCG->camera.position = Vector3Add(UCG->camera.position, mov);
//             UCG->camera.target = Vector3Add(UCG->camera.target, mov);
//         }
    
//         Vector2 mouseDelta = GetMouseDelta();
    
//         Vector3 view = Vector3Subtract(UCG->camera.target, UCG->camera.position);
    
//         float yaw = atan2f(view.x, view.z);
//         float pitch = -asinf(view.y / Vector3Length(view));
    
//         yaw -= mouseDelta.x * UCG->mouseSesi;
//         pitch -= mouseDelta.y * UCG->mouseSesi;
    
//         if(pitch > 1.5f){
//             pitch  = 1.5f;
//         }
//         if(pitch < -1.5f){
//             pitch = -1.5f;
//         }
    
//         Vector3 direction = {sinf(yaw) * cosf(pitch), -sinf(pitch), cosf(yaw) * cosf(pitch)};
    
//         UCG->camera.target = Vector3Add(UCG->camera.position, direction);
//         UpdateCamera(&UCG->camera, UCG->cameraMode);
// }