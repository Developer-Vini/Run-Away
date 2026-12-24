#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "raymath.h"
#include "camera.h"

#define MAX_COLLIDERS 64

typedef struct {
    BoundingBox boxes[MAX_COLLIDERS];
    int count;
} CollisionSystem;

void addCollider(CollisionSystem *system, BoundingBox box);
void updateCollisions(CollisionSystem *system, GameCamera *camera, Vector3 oldPosition);
void drawColliders(CollisionSystem *system);
#endif
