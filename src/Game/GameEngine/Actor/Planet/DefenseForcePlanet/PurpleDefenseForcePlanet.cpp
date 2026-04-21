#include "PurpleDefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APurpleDefenseForcePlanet::Begin()
    {
        ADefenseForcePlanet::Begin();

        OrbitingPlanet = GAMEWORLD->SpawnActor<AOrbitingSpherePlanet>(std::string("OrbitingPlanet"), this, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
    }

    void APurpleDefenseForcePlanet::Initialize()
    {
        float SurfaceRadius = 12.0f;
        ADefenseForcePlanet::Initialize("Purple Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 3, 50, math::MVector3::GetColorPurplePlanet());

        PlanetLockedParamText = { { "Unlocked at Phase 1" } };

        OrbitingPlanet->Initialize(5, 2, 20, math::MVector3::GetColorPurplePlanet() * 0.6, 28, 10 * math::M_DEG_TO_RAD, 90 * math::M_DEG_TO_RAD, math::MVector3(0,1,0).GetNormalized());
        this->AttachActor(OrbitingPlanet);

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp1"));
        AttachComp(this, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        TurretTrackComps.push_back(TurretTrackComp1);

        GTurretTrackComp* TurretTrackComp2 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp2"));
        AttachComp(this, TurretTrackComp2);
        TurretTrackComp2->Initialize(SurfaceRadius, math::MVector3::OneVector().GetNormalized(), math::MVector3::GetColorGold());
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