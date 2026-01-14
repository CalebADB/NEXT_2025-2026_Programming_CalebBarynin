#include "PressureWave.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void APressureWave::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GPressureWavePhysicalComp>(std::string("PressureWavePhysicalComp"));
        AttachComp(this, PhysicalComp);

    }

    void APressureWave::Update(float deltaTime)
    {


        AActor::Update(deltaTime);
    }
    void APressureWave::Render()
    {


        AActor::Render();
    }

};
