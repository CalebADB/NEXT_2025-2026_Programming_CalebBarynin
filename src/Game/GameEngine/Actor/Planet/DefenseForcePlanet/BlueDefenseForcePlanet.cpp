#include "BlueDefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueDefenseForcePlanet::Begin()
    {
        ADefenseForcePlanet::Begin();

    }

    void ABlueDefenseForcePlanet::Initialize()
    {
        float SurfaceRadius = 6.0f;
        ADefenseForcePlanet::Initialize("Blue Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 1, 50, math::MVector3::GetColorBluePlanet());

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp1"));
        AttachComp(this, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp1);
    }

    void ABlueDefenseForcePlanet::Update(float deltaTime)
    {
        ADefenseForcePlanet::Update(deltaTime);

        if (GetActorRoot() == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "DebugCameraComp is nullptr");
        }
    }
}