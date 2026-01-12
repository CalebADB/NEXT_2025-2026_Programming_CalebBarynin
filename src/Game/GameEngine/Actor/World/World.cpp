#include "World.h"

namespace ge
{
    void AWorld::BeginWorld()
    {
        ge::debug::Output(ge::debug::EOutputType::Always, "BeginWorld(), %s", Name.c_str());

    }


    void AWorld::UpdateWorld(float deltaTime)
	{
        ge::debug::Output(ge::debug::EOutputType::Always, "UpdateWorld()");
    }

    void AWorld::RenderWorld()
    {        
        ge::debug::Output(ge::debug::EOutputType::Always, "RenderWorld()");

    }
};
