#include "Prop.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void AProp::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GPropPhysicalComp>(std::string("PropPhysicalComp"));
        AttachComp(this, PhysicalComp);

        PlanetNavigationComp = GAMEWORLD->NewComp<GPlanetNavigationComp >(std::string("PlanetNavigationComp"));
        AttachComp(this, PlanetNavigationComp);
    }
    void AProp::Initialize(float Mass, math::MVector3 Velocity, float GroundDisplacement)
    {
        PhysicalComp->Initialize(Mass, Velocity);
        PlanetNavigationComp->Initialize(PhysicalComp, GroundDisplacement);
    }

    void AProp::Update(float deltaTime)
    {
        AActor::Update(deltaTime);
    }
    void AProp::Render()
    {
        AActor::Render();
    }

};
