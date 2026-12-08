#include "../include/houseEvent.h"
#include <math.h>


#define EXPLORATION_TIME 15.0f
#define DIZZY_TIME 5.0f
#define BLINK_TIME 7.0f
#define UNCONSCIOUS_TIME 3.0f
#define DIZZY_INTESITY 0.045f
#define DIZZY_SPEED 3.0f
#define FALL_DISTANCE 0.9f
#define FALL_BACK_ANGLE 90.0f
#define FALL_LOCK_UP 0.85f

static float blinkPulse(float time, float start, float closeTime, float openTime){
    if(time < start) return 0.0f;

    float elapsed = time - start;

    if(elapsed < closeTime){
        return elapsed / closeTime;
    }

    if(openTime <= 0.0f) return 1.0f;

    elapsed -= closeTime;

    if(elapsed < openTime){
        return 1.0f - elapsed / openTime;
    }

    return 0.0f;
}
void startHouseEvent(HouseEvent *event, GameCamera *camera, Weapon *weapon){
    event->state = HOUSE_EVENT_EPLORING;
    event->timer = 0.0f;

    event->originalPosition = camera->camera.position;
    event->origianlTarget = camera->camera.target;

    event->originalWeaponAngles = weapon->correctionAngles;
    event->originalWeaponOffset = weapon->offsetFromCamera;
}


bool updateHouseEvent(HouseEvent *event, GameCamera *camera, Weapon *weapon){
    if(event->state == HOUSE_EVENT_IDLE || event->state == HOUSE_EVENT_FINISHED){
        return false;
    }

    float deltaTime = GetFrameTime();
    event->timer += deltaTime;

    switch(event->state){
    case HOUSE_EVENT_EPLORING:
        if(event->timer >= EXPLORATION_TIME){
            event->timer = 0.0f;

            event->originalPosition = camera->camera.position;
            event->origianlTarget = camera->camera.target;

            event->state = HOUSE_EVENT_DIZZY;
        }
    break;

    case HOUSE_EVENT_DIZZY:
        camera->camera.target.x = event->origianlTarget.x + sinf(event->timer * DIZZY_SPEED) * DIZZY_INTESITY;
        camera->camera.target.y = event->origianlTarget.y + sinf(event->timer * DIZZY_SPEED * 0.7f) * (DIZZY_INTESITY * 0.7f);
        
        if(event->timer >= DIZZY_TIME){
            event->timer = 0.0f;
            camera->camera.target = event->origianlTarget;
            event->state = HOUSE_EVENT_BLINKING;
        }
    break;
        
    case HOUSE_EVENT_BLINKING:
            if(event->timer >= BLINK_TIME){
                event->timer = 0.0f;
                event->state = HOUSE_EVENT_UNCONSCIOUS;
            }
    break;
    case HOUSE_EVENT_UNCONSCIOUS: {
        float progress =  event->timer / UNCONSCIOUS_TIME;

        if(progress > 1.0f){
            progress = 1.0f;
        }
        float fall = progress * progress * (3.0f - 2.0f * progress);

        Vector3 direction = Vector3Subtract(event->origianlTarget, event->originalPosition);
        direction = Vector3Normalize(direction);

        Vector3 rotated = { direction.x, direction.y + FALL_LOCK_UP * fall, direction.z};
        rotated = Vector3Normalize(rotated);

        camera->camera.target = event->origianlTarget;
        camera->camera.position = event->originalPosition;
        camera->camera.position.y -= FALL_DISTANCE * fall;
        camera->camera.target.y -=  FALL_DISTANCE * fall;

        weapon->offsetFromCamera.x = event->originalWeaponOffset.x + 0.55f * fall;
        weapon->offsetFromCamera.y = event->originalWeaponOffset.y - 0.35f * fall;
        weapon->offsetFromCamera.z = event->originalWeaponOffset.z - 0.12f * fall;

        weapon->correctionAngles.y = event->originalWeaponAngles.y;
        weapon->correctionAngles.z = event->originalWeaponAngles.z + 70.0f * fall;
        weapon->correctionAngles.x = event->originalWeaponAngles.x;

        if(event->timer >= UNCONSCIOUS_TIME){
            event->timer = 0.0f;
            event->state = HOUSE_EVENT_WAITING_DIMENSTION;

            return true;
        }

        break;
    }
    default:
        break;
    }
    return false;   
}

void drawHouseEvent(HouseEvent *event){
    float alpha = 0.0f;

    switch (event->state){
    case HOUSE_EVENT_DIZZY:
        alpha = 35.0f + sinf(event->timer * 6.0f) * 15.0f;
        /* code */
        break;
    case HOUSE_EVENT_BLINKING: {
        float a1 = blinkPulse(event->timer, 0.80f, 0.35f, 0.50f);
        float a2 = blinkPulse(event->timer, 2.80f, 0.45f, 0.65f);
        float a3 = blinkPulse(event->timer, 4.80f, 0.70f, 0.0f);

        float pulse = fmaxf(a1, fmaxf(a2, a3));

        alpha = pulse * 255.0f;
        
        break;
    }
    case HOUSE_EVENT_UNCONSCIOUS:
        alpha = (event->timer / UNCONSCIOUS_TIME) * 255.0f;
        break;
    case HOUSE_EVENT_WAITING_DIMENSTION:
        alpha = 255.0f;
        break;
    default:
        break;
    }

    if(alpha > 255.0f){
        alpha = 255.0f;
    }
    if(alpha < 0.0f){
        alpha = 0.0f;
    }
    if(alpha > 0.0f){
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, (unsigned char)alpha});
    }
}

bool houseEventLocks(HouseEvent *event){
    return event->state == HOUSE_EVENT_DIZZY || event->state == HOUSE_EVENT_BLINKING || event->state == HOUSE_EVENT_UNCONSCIOUS || event->state == HOUSE_EVENT_WAITING_DIMENSTION;
}
void finihHouseEvent(HouseEvent *event, Weapon *weapon){
    event->state = HOUSE_EVENT_FINISHED;
    event->timer = 0.0f;

    weapon->offsetFromCamera = event->originalWeaponOffset;
    weapon->correctionAngles = event->originalWeaponAngles;
}

// 