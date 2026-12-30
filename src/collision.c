#include "../include/collision.h"

static Vector3 getVertex(Mesh mesh, int index){
    return (Vector3){
        mesh.vertices[index * 3],
        mesh.vertices[index * 3 + 1],
        mesh.vertices[index * 3 + 2]
    };
}

static void getTriangle(Mesh mesh, int index, Vector3 *a, Vector3 *b, Vector3 *c){
    int i = index * 3;

    if(mesh.indices){
        *a = getVertex(mesh, mesh.indices[i]);
        *b = getVertex(mesh, mesh.indices[i + 1]);
        *c = getVertex(mesh, mesh.indices[i + 2]);
    }else{
        *a = getVertex(mesh, i);
        *b = getVertex(mesh, i + 1);
        *c = getVertex(mesh, i + 2);
    }
}


// static Vector3 cl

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
    
        if(collision){
            Vector3 correction = Vector3Subtract(oldPosition, camera->camera.position);
            camera->camera.position = oldPosition;

            camera->camera.target = Vector3Add(camera->camera.target, correction);

            break;
            
        }
    }
}


void addMeshColider(CollisionSystem *system, Mesh mesh){
    if(system->meshCount < MAX_MESH_COLLIDERS){
        system->mesh[system->meshCount] = mesh;

        system->meshCount++;
    }
}

void drawColliders(CollisionSystem *system){
    for(int i = 0; i < system->count; i++){
        DrawBoundingBox(system->boxes[i], RED);
    }
}
