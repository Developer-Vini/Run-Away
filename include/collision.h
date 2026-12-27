#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "raymath.h"
#include "camera.h"

#define MAX_COLLIDERS 64
#define MAX_MESH_COLLIDERS 32

typedef struct {
    BoundingBox boxes[MAX_COLLIDERS];
    int count;

    Mesh mesh[MAX_MESH_COLLIDERS];
    int meshCount;

} CollisionSystem;

void addCollider(CollisionSystem *system, BoundingBox box);
void updateCollisions(CollisionSystem *system, GameCamera *camera, Vector3 oldPosition);
void drawColliders(CollisionSystem *system);
void addMeshColider(CollisionSystem *system, Mesh mesh);
#endif
