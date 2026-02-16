#include "Warrior.h"
#include "Timing.h"
#include "Renderer.h"

static constexpr float W = 69.0f;
static constexpr float H = 44.0f;

void Warrior::Init(const char* tgaPath)
{
    sheet = new SpriteSheet();
    sheet->Load(tgaPath);
    sheet->SetSize(17, 6, (unsigned char)W, (unsigned char)H);

    sheet->AddAnimation(EN_AN_IDLE, 0, 6, animSpeed, true);
    sheet->AddAnimation(EN_AN_RUN, 6, 8, animSpeed, true);

    
    sheet->AddAnimation(EN_AN_DEATH, 27, 10, animSpeed, false);

    //dying = false;
   // dead = false;
}

void Warrior::Shutdown()
{
    delete sheet;
    sheet = nullptr;
}

void Warrior::StartDying()
{
    if (dead || dying) return;
    dying = true;

    // чтобы death всегда начинался с 1 кадра
    if (sheet) sheet->RestartAnim(EN_AN_DEATH);
}

void Warrior::Update(float dt)
{
    if (dead) return;

    if (!dying)
    {
        x += speed * dt;
    }
    else
    {
        // ждать пока death закончится
        if (sheet && sheet->IsAnimFinished(EN_AN_DEATH))
        {
            dead = true;
        }
    }
}

void Warrior::Render(SDL_Renderer* sdlRenderer)
{
    (void)sdlRenderer;
    if (dead || !sheet) return;

    SDL_FRect dst{ x, y, W, H };

    AnimationNames anim = EN_AN_RUN;
    if (dying) anim = EN_AN_DEATH;

    SDL_FRect src = sheet->Update(anim, Timing::Instance().GetDeltaTime());
    Renderer::Instance().RenderTexture(sheet, src, dst);
}

SDL_FRect Warrior::GetBounds() const
{
    return SDL_FRect{ x, y, W, H };
}
