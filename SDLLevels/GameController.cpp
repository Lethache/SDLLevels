#include "GameController.h"

#include "Renderer.h"
#include "Timing.h"
#include "AssetController.h"

#include "Level1.h"
#include "Level2.h"

#include "SpriteAnim.h"
#include "SpriteSheet.h"
#include "ObjectPool.h"

GameController::GameController()
{
    m_event = {};
}

GameController::~GameController()
{
}

void GameController::RunGame()
{
    // 1) Asset memory before any texture loads
    AssetController::Instance().Initialize(1024 * 1024 * 64); // 64 MB

    // 2) Renderer
    Renderer::Instance().Initialize(1920, 1080);

    // 3) Pools (must be created before SpriteSheet::AddAnimation calls)
    SpriteAnim::Pool = new ObjectPool<SpriteAnim>();
    SpriteSheet::Pool = new ObjectPool<SpriteSheet>();

    // 4) Levels
    Level1 level1;
    Level2 level2;

    bool inLevel1 = true;
    level1.Start();

    bool running = true;
    m_event = {};

    while (running)
    {
        // events
        while (SDL_PollEvent(&m_event))
        {
            if (m_event.type == SDL_EVENT_QUIT)
                running = false;

            if (m_event.type == SDL_EVENT_KEY_DOWN && m_event.key.key == SDLK_ESCAPE)
                running = false;
        }

        // timing
        Timing::Instance().Tick();
        float dt = Timing::Instance().GetDeltaTime();

        // update + render
        if (inLevel1)
        {
            level1.Update(dt);
            level1.Render(Renderer::Instance().GetRenderer());

            if (level1.WantsLevel2())
            {
                level1.Stop();
                level2.Start();
                inLevel1 = false;
            }
        }
        else
        {
            level2.Update(dt);
            level2.Render(Renderer::Instance().GetRenderer());

            if (level2.WantsQuit())
                running = false;
        }

        // present
        SDL_RenderPresent(Renderer::Instance().GetRenderer());
    }

    // cleanup levels
    if (inLevel1) level1.Stop();
    else level2.Stop();

    // cleanup pools
    delete SpriteAnim::Pool;
    SpriteAnim::Pool = nullptr;

    delete SpriteSheet::Pool;
    SpriteSheet::Pool = nullptr;

    // renderer shutdown
    Renderer::Instance().Shutdown();
}
