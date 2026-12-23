#include "../include/collision.h"

void addCollider(CollisionSystem *system, BoundingBox box){
    if(system->count < MAX_COLLIDERS){
        system->boxes[system->count] = box;
        system->count++;
    }
}
