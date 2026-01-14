#include "Planet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void APlanet::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GPlanetPhysicalComp>(std::string("PlanetPhysicalComp"));
        AttachComp(this, PhysicalComp);
    }

    void APlanet::Initialize(float Mass, math::MVector3 Velocity)
    {
        PhysicalComp->Initialize(Mass, Velocity);
    }

    void APlanet::Update(float deltaTime)
    {
        AActor::Update(deltaTime);
    }
    void APlanet::Render()
    {
        AActor::Render();
    }

};
