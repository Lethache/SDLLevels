#include "Rock.h"
#include "Timing.h"
#include "Renderer.h"

static constexpr float RW = 20.0f;
static constexpr float RH = 20.0f;

void Rock::Init(const char* tgaPath)
{
    sheet = new SpriteSheet();
    sheet->Load(tgaPath);

   
    sheet->SetSize(1, 4, (unsigned char)RW, (unsigned char)RH);

  
    sheet->AddAnimation(EN_AN_RUN, 0, 4, animSpeed, true);

    dead = false;
}

void Rock::Shutdown()
{
    delete sheet;
    sheet = nullptr;
}

void Rock::Update(float dt)
{
    if (dead) return;
    y += speed * dt;

   
    if (y > 1080.0f + 100.0f)
        dead = true;
}

void Rock::Render(SDL_Renderer* sdlRenderer)
{
    (void)sdlRenderer;
    if (dead || !sheet) return;

    SDL_FRect dst{ x, y, RW, RH };
    SDL_FRect src = sheet->Update(EN_AN_RUN, Timing::Instance().GetDeltaTime());

    Renderer::Instance().RenderTexture(sheet, src, dst);
}

SDL_FRect Rock::GetBounds() const
{
    return SDL_FRect{ x, y, RW, RH };
}
