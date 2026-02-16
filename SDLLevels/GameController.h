#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "StandartIncludes.h"
#include "Singleton.h"

class GameController : public Singleton<GameController>
{
public:
    GameController();
    virtual ~GameController();

    void RunGame();

private:
    SDL_Event m_event;
};

#endif
