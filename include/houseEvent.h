#ifndef HOUSE_EVENT_H
#define HOUSE_EVENT_H

#include "raylib.h"
#include "camera.h"
#include "weapon.h"

typedef enum{
    HOUSE_EVENT_IDLE,
    HOUSE_EVENT_EPLORING,
    HOUSE_EVENT_DIZZY,
    HOUSE_EVENT_BLINKING,
    HOUSE_EVENT_UNCONSCIOUS,
    HOUSE_EVENT_WAITING_DIMENSTION,
    HOUSE_EVENT_FINISHED
} HouseEventState;

typedef struct {
    HouseEventState state;
    float timer;
    Vector3 originalPosition;
    Vector3 origianlTarget;

    Vector3 originalWeaponOffset;
    Vector3 originalWeaponAngles;
    /* data */
} HouseEvent;

void startHouseEvent(HouseEvent *event, GameCamera *camera, Weapon *weapon);
void drawHouseEvent(HouseEvent *event);
bool updateHouseEvent(HouseEvent *event, GameCamera *camera, Weapon *weapon);
bool houseEventLocks(HouseEvent *event);
void finihHouseEvent(HouseEvent *event, Weapon *weapon); 
#endif