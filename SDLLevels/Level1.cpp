
#include "Level1.h"
#include <fstream>
#include <cstdlib>
#include "Renderer.h"

static float RandRange(float a, float b)
{
    float t = (float)rand() / (float)RAND_MAX;
    return a + (b - a) * t;
}

static float MapAnimSpeed(float speed, float minS, float maxS)
{
    if (maxS <= minS) return 4.8f;
    float k = (speed - minS) / (maxS - minS);
    return 4.8f + k * (6.0f - 4.8f);
}

void Level1::Start()
{
    m_time = 0.0f;
    m_autoSaved = false;
    m_goLevel2 = false;

    // FPS init
    m_prevCounter = SDL_GetPerformanceCounter();
    m_fps = 0.0;

    SpawnWarriors();
}

void Level1::Stop()
{
    for (auto& w : m_warriors) w.Shutdown();
    m_warriors.clear();
}

void Level1::SpawnWarriors()
{
    m_warriors.resize(10);

    float minS = 999999.0f, maxS = -999999.0f;
    float speeds[10];

    for (int i = 0; i < 10; i++)
    {
        speeds[i] = RandRange(80.0f, 100.0f);
        if (speeds[i] < minS) minS = speeds[i];
        if (speeds[i] > maxS) maxS = speeds[i];
    }

    for (int i = 0; i < 10; i++)
    {
        Warrior& w = m_warriors[i];
        w.x = -80.0f;
        w.y = 10.0f + i * 100.0f;

        w.speed = speeds[i];
        w.animSpeed = MapAnimSpeed(speeds[i], minS, maxS);

        w.dying = false;
        w.dead = false;

        w.Init(m_spritePath);
    }
}

void Level1::Update(float dt)
{
    // FPS
    Uint64 now = SDL_GetPerformanceCounter();
    double seconds = (double)(now - m_prevCounter) / (double)SDL_GetPerformanceFrequency();
    m_prevCounter = now;
    if (seconds > 0.0) m_fps = 1.0 / seconds;

    m_time += dt;

    for (auto& w : m_warriors)
        w.Update(dt);

    // autosave+load at 5 sec
    if (!m_autoSaved && m_time >= 5.0f)
    {
        Save("Level1.bin");
        Load("Level1.bin");
        m_autoSaved = true;
    }

    // switch to Level2 when FIRST warrior disappears off-screen
    SDL_Point ws = Renderer::Instance().GetWindowSize();
    if (!m_warriors.empty() && (m_warriors[0].GetBounds().x > (float)ws.x))
        m_goLevel2 = true;
}

void Level1::Render(SDL_Renderer* sdlRenderer)
{
    // grey background (128,128,128)
    SDL_SetRenderDrawColor(sdlRenderer, 128, 128, 128, 255);
    SDL_RenderClear(sdlRenderer);

    SDL_Color blue{ 0, 120, 255, 255 };

    // ONE TOP LINE like professor
    std::string line =
        "Frames Per Second: " + std::to_string((int)m_fps) +
        "     Game Time: " + std::to_string((int)m_time) +
        "     Auto Saved: " + std::string(m_autoSaved ? "Yes" : "No");

    Renderer::Instance().DrawText(line, 10, 5, blue);

    for (auto& w : m_warriors)
        w.Render(sdlRenderer);
}

void Level1::Save(const char* file)
{
    std::ofstream out(file, std::ios::binary);
    if (!out.is_open()) return;

    out.write((char*)&m_time, sizeof(m_time));
    out.write((char*)&m_autoSaved, sizeof(m_autoSaved));

    int n = (int)m_warriors.size();
    out.write((char*)&n, sizeof(n));

    for (auto& w : m_warriors)
    {
        out.write((char*)&w.x, sizeof(w.x));
        out.write((char*)&w.y, sizeof(w.y));
        out.write((char*)&w.speed, sizeof(w.speed));
        out.write((char*)&w.animSpeed, sizeof(w.animSpeed));
        out.write((char*)&w.dying, sizeof(w.dying));
        out.write((char*)&w.dead, sizeof(w.dead));
    }
}

void Level1::Load(const char* file)
{
    Stop();

    std::ifstream in(file, std::ios::binary);
    if (!in.is_open()) return;

    in.read((char*)&m_time, sizeof(m_time));
    in.read((char*)&m_autoSaved, sizeof(m_autoSaved));

    int n = 0;
    in.read((char*)&n, sizeof(n));

    m_warriors.resize(n);

    for (int i = 0; i < n; i++)
    {
        Warrior& w = m_warriors[i];

        in.read((char*)&w.x, sizeof(w.x));
        in.read((char*)&w.y, sizeof(w.y));
        in.read((char*)&w.speed, sizeof(w.speed));
        in.read((char*)&w.animSpeed, sizeof(w.animSpeed));
        in.read((char*)&w.dying, sizeof(w.dying));
        in.read((char*)&w.dead, sizeof(w.dead));

        w.Init(m_spritePath);

        // if he was dying before save -> continue death after load
        if (w.dying && !w.dead)
            w.StartDying();
    }
}
