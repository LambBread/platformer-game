#include "Enemy.hpp"

#include "Level.hpp"
#include "Player.hpp"
#include "Resources.hpp"

void Enemy::OnCreate()
{
    Entity::OnCreate();
}

// NOTE: maybe change to manual?
void Enemy::RandomPosition(Level* lev)
{
    std::uniform_real_distribution<float> distX(lev->minX, lev->maxX);
    std::uniform_real_distribution<float> distY(lev->minY, lev->maxY);
    do
    {
        hitbox.x = distX(resources->gen);
        hitbox.y = distY(resources->gen);
    } while (lev->TouchingSolid(hitbox) || !AboveFloor());
    // std::cout << "HEWWO " << hitbox.x << " " << hitbox.y << "\n";
}

int Enemy::GetChoice()
{
    constexpr float DETECTION_RANGE = 300.0f;
    constexpr float JUMP_DISTANCE   = 100.0f;
    float           distanceX       = player->GetHitbox().x - hitbox.x;
    float           absDistanceX    = std::abs(distanceX);

    if (absDistanceX > DETECTION_RANGE)
    {
        return 0;
    }

    bool movingLeft    = (distanceX > 0);
    bool isClosePlayer = (absDistanceX < JUMP_DISTANCE);
    bool isBlocked     = NearWall() || NearLedge();

    if (isClosePlayer || isBlocked)
    {
        if (movingLeft)
        {
            return 4;
        }
        return 5;
    }
    if (movingLeft)
    {
        return 1;
    }
    return 2;
}

void Enemy::OnUpdate(float fDeltaTime)
{
    Entity::OnUpdate(fDeltaTime);

    // std::uniform_int_distribution<int> dist(0, 5);
    std::uniform_real_distribution<float> dist2(0.1f, 0.2f);
    // if((player->GetHitbox().x - hitbox.x) > 40.0f)
    //{
    //     tempChoice = 1;
    // }
    // else if((player->GetHitbox().x - hitbox.x) < -40.0f)
    //{
    //     tempChoice = 2;
    // }
    timer += fDeltaTime;
    if (timer >= waitTime)
    {
        timer         = 0.0f;
        currentChoice = GetChoice();
        // currentChoice = dist(resources->gen);
        waitTime = dist2(resources->gen);
    }
}

void Enemy::OnDraw()
{
    DrawRectangleRec(hitbox, RED);
}

void Enemy::MovementControls(float fDeltaTime)
{
    if (currentChoice == 1 || currentChoice == 4)
    {
        velocity.x += -SPEED * fDeltaTime;
    }
    if (currentChoice == 2 || currentChoice == 5)
    {
        velocity.x += SPEED * fDeltaTime;
    }
    if ((currentChoice == 3 || currentChoice == 4 || currentChoice == 5) &&
        onGround)
    {
        velocity.y = -JUMP_SPEED;
        onGround   = false;
    }
}
