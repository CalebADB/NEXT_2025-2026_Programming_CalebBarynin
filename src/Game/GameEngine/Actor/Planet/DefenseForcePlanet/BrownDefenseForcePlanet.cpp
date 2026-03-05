#include "BrownDefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABrownDefenseForcePlanet::Begin()
    {
        ASpherePlanet::Begin();

    }

    void ABrownDefenseForcePlanet::Initialize()
    {
        float SurfaceRadius = 6.0f;
        ADefenseForcePlanet::Initialize("Brown Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 1, 50, math::MVector3::GetColorRosyBrown());

        GTurretTrackComp* TurretTrackComp = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp"));
        AttachComp(this, TurretTrackComp);
        TurretTrackComp->Initialize(SurfaceRadius, math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp);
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