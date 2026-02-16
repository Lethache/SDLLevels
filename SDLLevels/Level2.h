
#pragma once
#include "StandartIncludes.h"
#include "Warrior.h"
#include "Rock.h"
#include <vector>

class Level2
{
public:
    void Start();
    void Stop();

    void Update(float dt);
    void Render(SDL_Renderer* sdlRenderer);

    bool WantsQuit() const { return m_quit; }

private:
    void SpawnWarriors();
    void SpawnRocks();

    void Save(const char* file);
    void Load(const char* file);

private:
    std::vector<Warrior> m_warriors;
    std::vector<Rock>    m_rocks;

    float  m_time = 0.0f;
    bool   m_autoSaved = false;
    bool   m_quit = false;

    Uint64 m_prevCounter = 0;
    double m_fps = 0.0;

    const char* m_warriorPath = "D:/c++/MidTerm/SDLLevels/Assets/Textures/Warrior.tga";
    const char* m_rockPath = "D:/c++/MidTerm/SDLLevels/Assets/Textures/Rock.tga";
};
