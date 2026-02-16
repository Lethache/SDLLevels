
#pragma once
#include "StandartIncludes.h"
#include "SpriteSheet.h"

class Warrior
{
public:
    float x = 0.0f;
    float y = 0.0f;

    float speed = 0.0f;
    float animSpeed = 5.0f;

    bool dying = false;
    bool dead = false;

    void Init(const char* tgaPath);
    void Shutdown();

    void Update(float dt);
    void Render(SDL_Renderer* sdlRenderer);

    void StartDying();
    SDL_FRect GetBounds() const;

private:
    SpriteSheet* sheet = nullptr;
};
