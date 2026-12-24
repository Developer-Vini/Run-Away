#include "../include/collision.h"

void addCollider(CollisionSystem *system, BoundingBox box){
    if(system->count < MAX_COLLIDERS){
        system->boxes[system->count] = box;
        system->count++;
    }
}

void updateCollisions(CollisionSystem *system, GameCamera *camera, Vector3 oldPosition){
    Vector3 PC = camera->camera.position;
    PC.y -= 0.60f;

    Vector3 oldCenter = oldPosition;
    oldCenter.y -= 0.60f;

    for(int i = 0; i < system->count; i++){
        BoundingBox box = system->boxes[i];

        bool collision = CheckCollisionBoxSphere(box, PC, 0.30f);
        bool oldCollision = CheckCollisionBoxSphere(box, oldCenter, 0.30f);
    
        if(collision && !oldCollision){
            Vector3 correction = Vector3Subtract(oldPosition, camera->camera.position);
            camera->camera.position = oldPosition;

            camera->camera.target = Vector3Add(camera->camera.target, correction);

            break;
            
        }
    }
}

void drawColliders(CollisionSystem *system){
    for(int i = 0; i < system->count; i++){
        DrawBoundingBox(system->boxes[i], RED);
    }
}