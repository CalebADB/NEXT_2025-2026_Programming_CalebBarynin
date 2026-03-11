#include "PurpleDefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APurpleDefenseForcePlanet::Begin()
    {
        ADefenseForcePlanet::Begin();

    }

    void APurpleDefenseForcePlanet::Initialize()
    {
        float SurfaceRadius = 12.0f;
        ADefenseForcePlanet::Initialize("Brown Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 1, 50, math::MVector3::GetColorPurplePlanet());

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp1"));
        AttachComp(this, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp1);

        GTurretTrackComp* TurretTrackComp2 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp2"));
        AttachComp(this, TurretTrackComp2);
        TurretTrackComp2->Initialize(SurfaceRadius, math::MVector3(1, 1, 1).GetNormalized(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp2);
    }

    void APurpleDefenseForcePlanet::Update(float deltaTime)
    {
        ADefenseForcePlanet::Update(deltaTime);

        if (GetActorRoot() == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "DebugCameraComp is nullptr");
        }
    }
}