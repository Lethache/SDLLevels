
#pragma once
#include "StandartIncludes.h"
#include "Warrior.h"
#include <vector>

class Level1
{
public:
    void Start();
    void Stop();

    void Update(float dt);
    void Render(SDL_Renderer* sdlRenderer);

    bool WantsLevel2() const { return m_goLevel2; }
    bool AutoSaved()  const { return m_autoSaved; }
    int  GetSeconds() const { return (int)m_time; }

private:
    void SpawnWarriors();
    void Save(const char* file);
    void Load(const char* file);

private:
    std::vector<Warrior> m_warriors;

    float  m_time = 0.0f;
    bool   m_autoSaved = false;
    bool   m_goLevel2 = false;

    // FPS
    Uint64 m_prevCounter = 0;
    double m_fps = 0.0;

    const char* m_spritePath = "D:/c++/MidTerm/SDLLevels/Assets/Textures/Warrior.tga";
};
