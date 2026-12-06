#include "../include/houseEvent.h"
#include <math.h>

#define EXPLORATION_TIME 8.0f
#define DIZZY_TIME 5.0f
#define BLINK_TIME 6.0f
#define UNCONSCIOUS_TIME 3.0f
#define DIZZY_INTESITY 0.045f
#define DIZZY_SPEED 3.0f
#define FALL_DISTANCE 0.55f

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
        float drop = 0.55f * fall;

        camera->camera.target = event->origianlTarget;
        camera->camera.position = event->originalPosition;
        camera->camera.position.y -= drop;
        camera->camera.target.y -= drop;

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
        float a1 = blinkPulse(event->timer, 0.50f, 0.20f, 0.35f);
        float a2 = blinkPulse(event->timer, 2.00f, 0.30f, 0.45f);
        float a3 = blinkPulse(event->timer, 3.80f, 0.50f, 0.0f);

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
void finihHouseEvent(HouseEvent *event){
    event->state = HOUSE_EVENT_FINISHED;
    event->timer = 0.0f;
}
