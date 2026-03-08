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

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp1"));
        AttachComp(this, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp1);

        GTurretTrackComp* TurretTrackComp2 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp2"));
        AttachComp(this, TurretTrackComp2);
        TurretTrackComp2->Initialize(SurfaceRadius, math::MVector3::RightVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp2);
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