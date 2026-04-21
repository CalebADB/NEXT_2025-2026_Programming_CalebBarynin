#include "BrownDefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABrownDefenseForcePlanet::Begin()
    {
        ADefenseForcePlanet::Begin();

    }

    void ABrownDefenseForcePlanet::Initialize()
    {
        float SurfaceRadius = 5.0f;
        ADefenseForcePlanet::Initialize("Brown Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 1, 30, math::MVector3::GetColorBrownPlanet());

        PlanetLockedParamText = { { "Unlocked at Phase 2" } };

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp1"));
        AttachComp(this, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp1);
    }

    void ABrownDefenseForcePlanet::Update(float deltaTime)
    {
        ADefenseForcePlanet::Update(deltaTime);

        if (GetActorRoot() == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "DebugCameraComp is nullptr");
        }
    }
}