#include "OrbitingSpherePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void AOrbitingSpherePlanet::Begin()
    {
        ASpherePlanet::Begin();

        OrbitComp = GAMEWORLD->NewComp<GOrbitComp>(std::string("OrbitComp"));
        AttachComp(this, OrbitComp);
    }

    void AOrbitingSpherePlanet::Initialize(
        float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color, 
        float OrbitRadius, float OrbitAngularSpeed, float OrbitAngularDistance, math::MVector3 OrbitAxis
    )
    {
        ASpherePlanet::Initialize(1.0f, math::MVector3::ZeroVector(), SurfaceRadius, GravityStrength, GravityReachRadius, Color);

        OrbitComp->Initialize(OrbitRadius, OrbitAngularSpeed, OrbitAngularDistance, OrbitAxis);
    }

    void AOrbitingSpherePlanet::Update(float deltaTime)
    {
        ASpherePlanet::Update(deltaTime);

        math::MTransformData LocalTransformData = GetLocalTransformData();
        LocalTransformData.Position = OrbitComp->GetOrbitRelPosition();
        LocalTransformData.Rotation = OrbitComp->GetOrbitRelRotation();
        SetLocalTransformData(LocalTransformData);
    }
}