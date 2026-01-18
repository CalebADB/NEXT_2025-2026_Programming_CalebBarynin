#include "DefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ADefenseForcePlanet::Begin()
    {
        ASpherePlanet::Begin();

        TurretTrackComp = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp"));
        AttachComp(this, TurretTrackComp);
    }

    void ADefenseForcePlanet::Initialize(float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color)
    {
        ASpherePlanet::Initialize(1.0f, math::MVector3::ZeroVector(), SurfaceRadius, GravityStrength, GravityReachRadius, Color);

        TurretTrackComp->Initialize(SurfaceRadius, TurretTrackDisplacement, math::MVector3::GetColorGold());

    }

    GTurretTrackComp* ADefenseForcePlanet::GetTurretTrackComp()
    {
        return TurretTrackComp;
    }

    void ADefenseForcePlanet::Update(float deltaTime)
    {
        ASpherePlanet::Update(deltaTime);
    }
}