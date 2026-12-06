#include "../include/houseEvent.h"
#include <math.h>

#define EXPLORATION_TIME 5.0f
#define DIZZY_TIME 2.5f
#define BLINK_TIME 2.2f

static float blinkPulse(float time, float start, float closeTime, float openTime){
    if(time < start) return 0.0f;

    float elapsed = time - start;

    if(elapsed < closeTime){
        return elapsed / closeTime;
    }

    if(openTime <= 0.0f) return 1.0f;

    elapsed -= closeTime;

    if(elapsed < openTime){
        return elapsed / openTime;
    }

    return 0.0f;
}
void startHouseEvent(HouseEvent *event, GameCamera *camera){
    event->state = HOUSE_EVENT_EPLORING;
    event->timer = 0.0f;

    event->originalPosition = camera->camera.position;
    event->origianlTarget = camera->camera.target;
}

bool updateHouseEvent(HouseEvent *event, GameCamera *camera){
    if(event->state == HOUSE_EVENT_IDLE || event->state == HOUSE_EVENT_FINISHED){
        return false;
    }

    float deltaTime = GetFrameTime();
    event->timer += deltaTime;

    switch(event->state){
    case HOUSE_EVENT_EPLORING:
        if(event->timer >= EXPLORATION_TIME){
            event->timer >= 0.0f;

            event->originalPosition = camera->camera.position;
            event->origianlTarget = camera->camera.target;

            event->state = HOUSE_EVENT_DIZZY;
        }
    break;
        
    case HOUSE_EVENT_DIZZY:
        camera->camera.target.x = event->origianlTarget.x + sinf(event->timer * 5.0f) * 0.045f;
        camera->camera.target.y = event->origianlTarget.y + sinf(event->timer * 3.5f) * 0.035f;
        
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
        float progress =  event->timer / 1.5f;

        if(progress > 1.0f){
            progress = 1.0f;
        }
        float fall = progress * progress * (3.0f - 2.0f * progress);
        float drop = 0.55f * fall;

        camera->camera.target = event->origianlTarget;
        camera->camera.position = event->originalPosition;
        camera->camera.position.y -= drop;
        camera->camera.target.y -= drop;

        if(event->timer >= 1.5f){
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