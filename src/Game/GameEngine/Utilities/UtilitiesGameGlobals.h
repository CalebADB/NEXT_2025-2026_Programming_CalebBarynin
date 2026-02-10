#ifndef _UTILITIESGLOBALS_H
#define _UTILITIESGLOBALS_H

#include "GameEngine/Actor/World/World.h"
#include "GameEngine/Actor/World/DebugWorld.h"

namespace ge
{
    class AWorld;
    class ADebugWorld;

    extern AWorld* GAMEWORLD;
    extern ADebugWorld* DEBUGGAMEWORLD;

    inline bool B_SHOULD_DRAW_COLLIDER = false;
};

#endif //_UTILITIESGLOBALS_H
