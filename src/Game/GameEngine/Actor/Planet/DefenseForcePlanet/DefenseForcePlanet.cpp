#include "DefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ADefenseForcePlanet::Begin()
    {
        ASpherePlanet::Begin();

        OrbitComp = GAMEWORLD->NewComp<GOrbitComp>(std::string("OrbitComp"));
        AttachComp(this, OrbitComp);
    }

    void ADefenseForcePlanet::Initialize(
        float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color, 
        float OrbitRadius, float OrbitAngularSpeed, float OrbitAngularDistance, math::MVector3 OrbitAxis
    )
    {
        ASpherePlanet::Initialize(1.0f, math::MVector3::ZeroVector(), SurfaceRadius, GravityStrength, GravityReachRadius, Color);

        OrbitComp->Initialize(OrbitRadius, OrbitAngularSpeed, OrbitAngularDistance, OrbitAxis);
    }

    void ADefenseForcePlanet::Update(float deltaTime)
    {
        ASpherePlanet::Update(deltaTime);

        math::MTransformData LocalTransformData = GetLocalTransformData();
        LocalTransformData.Position = OrbitComp->GetOrbitRelPosition();
        LocalTransformData.Rotation = OrbitComp->GetOrbitRelRotation();
        SetLocalTransformData(LocalTransformData);
    }
}