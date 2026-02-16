
#include "Level2.h"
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

static bool Intersects(const SDL_FRect& a, const SDL_FRect& b)
{
    return (a.x < b.x + b.w) &&
        (a.x + a.w > b.x) &&
        (a.y < b.y + b.h) &&
        (a.y + a.h > b.y);
}

void Level2::Start()
{
    m_time = 0.0f;
    m_autoSaved = false;
    m_quit = false;

    m_prevCounter = SDL_GetPerformanceCounter();
    m_fps = 0.0;

    SpawnWarriors();
    SpawnRocks();
}

void Level2::Stop()
{
    for (auto& w : m_warriors) w.Shutdown();
    m_warriors.clear();

    for (auto& r : m_rocks) r.Shutdown();
    m_rocks.clear();
}

void Level2::SpawnWarriors()
{
    m_warriors.resize(10);

    // speeds for mapping anim speed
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

        w.Init(m_warriorPath);
    }
}

void Level2::SpawnRocks()
{
    m_rocks.resize(10);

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
        Rock& r = m_rocks[i];
        r.x = 50.0f + i * 100.0f;   
        r.y = -80.0f;
        r.speed = speeds[i];
        r.animSpeed = MapAnimSpeed(speeds[i], minS, maxS);

        r.Init(m_rockPath);
    }
}

void Level2::Update(float dt)
{
    // FPS
    Uint64 now = SDL_GetPerformanceCounter();
    double seconds = (double)(now - m_prevCounter) / (double)SDL_GetPerformanceFrequency();
    m_prevCounter = now;
    if (seconds > 0.0) m_fps = 1.0 / seconds;

    m_time += dt;

    for (auto& w : m_warriors) w.Update(dt);
    for (auto& r : m_rocks)    r.Update(dt);

    
    for (auto& r : m_rocks)
    {
        if (r.dead) continue;

        SDL_FRect rb = r.GetBounds();

        for (auto& w : m_warriors)
        {
            if (w.dead) continue;

            SDL_FRect wb = w.GetBounds();

            if (Intersects(rb, wb))
            {
                r.dead = true;
                w.StartDying();
                break;
            }
        }
    }

    
    for (int i = (int)m_rocks.size() - 1; i >= 0; --i)
    {
        if (m_rocks[i].dead)
        {
            m_rocks[i].Shutdown();
            m_rocks.erase(m_rocks.begin() + i);
        }
    }

    
    for (int i = (int)m_warriors.size() - 1; i >= 0; --i)
    {
        if (m_warriors[i].dead)
        {
            m_warriors[i].Shutdown();
            m_warriors.erase(m_warriors.begin() + i);
        }
    }

    
    if (!m_autoSaved && m_time >= 5.0f)
    {
        Save("Level2.bin");
        Load("Level2.bin");
        m_autoSaved = true;
    }

    SDL_Point ws = Renderer::Instance().GetWindowSize();

    
    if (!m_warriors.empty() && (m_warriors[0].GetBounds().x > (float)ws.x))
        m_quit = true;

    // quit if all dead 
    if (m_warriors.empty())
        m_quit = true;
}

void Level2::Render(SDL_Renderer* sdlRenderer)
{
    
    SDL_SetRenderDrawColor(sdlRenderer, 0, 128, 0, 255);
    SDL_RenderClear(sdlRenderer);

    // blue labels
    SDL_Color blue{ 0, 120, 255, 255 };
    std::string line =
        "Frames Per Second: " + std::to_string((int)m_fps) +
        "     Game Time: " + std::to_string((int)m_time) +
        "     Auto Saved: " + std::string(m_autoSaved ? "Yes" : "No");

    Renderer::Instance().DrawText(line, 10, 5, blue);

    for (auto& w : m_warriors) w.Render(sdlRenderer);
    for (auto& r : m_rocks)    r.Render(sdlRenderer);
}

void Level2::Save(const char* file)
{
    std::ofstream out(file, std::ios::binary);
    if (!out.is_open()) return;

    out.write((char*)&m_time, sizeof(m_time));
    out.write((char*)&m_autoSaved, sizeof(m_autoSaved));

    int wn = (int)m_warriors.size();
    out.write((char*)&wn, sizeof(wn));

    for (auto& w : m_warriors)
    {
        out.write((char*)&w.x, sizeof(w.x));
        out.write((char*)&w.y, sizeof(w.y));
        out.write((char*)&w.speed, sizeof(w.speed));
        out.write((char*)&w.animSpeed, sizeof(w.animSpeed));
        out.write((char*)&w.dying, sizeof(w.dying));
        out.write((char*)&w.dead, sizeof(w.dead));
    }

    int rn = (int)m_rocks.size();
    out.write((char*)&rn, sizeof(rn));

    for (auto& r : m_rocks)
    {
        out.write((char*)&r.x, sizeof(r.x));
        out.write((char*)&r.y, sizeof(r.y));
        out.write((char*)&r.speed, sizeof(r.speed));
        out.write((char*)&r.animSpeed, sizeof(r.animSpeed));
        out.write((char*)&r.dead, sizeof(r.dead));
    }
}

void Level2::Load(const char* file)
{
    Stop();

    std::ifstream in(file, std::ios::binary);
    if (!in.is_open()) return;

    in.read((char*)&m_time, sizeof(m_time));
    in.read((char*)&m_autoSaved, sizeof(m_autoSaved));

    int wn = 0;
    in.read((char*)&wn, sizeof(wn));
    m_warriors.resize(wn);

    for (int i = 0; i < wn; i++)
    {
        Warrior& w = m_warriors[i];
        in.read((char*)&w.x, sizeof(w.x));
        in.read((char*)&w.y, sizeof(w.y));
        in.read((char*)&w.speed, sizeof(w.speed));
        in.read((char*)&w.animSpeed, sizeof(w.animSpeed));
        in.read((char*)&w.dying, sizeof(w.dying));
        in.read((char*)&w.dead, sizeof(w.dead));

        w.Init(m_warriorPath);

       
        if (w.dying && !w.dead)
            w.StartDying();
    }

    int rn = 0;
    in.read((char*)&rn, sizeof(rn));
    m_rocks.resize(rn);

    for (int i = 0; i < rn; i++)
    {
        Rock& r = m_rocks[i];
        in.read((char*)&r.x, sizeof(r.x));
        in.read((char*)&r.y, sizeof(r.y));
        in.read((char*)&r.speed, sizeof(r.speed));
        in.read((char*)&r.animSpeed, sizeof(r.animSpeed));
        in.read((char*)&r.dead, sizeof(r.dead));

        r.Init(m_rockPath);
    }
}
