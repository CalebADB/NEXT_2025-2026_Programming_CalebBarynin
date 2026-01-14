#include "SpherePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void ASpherePlanet::Begin()
    {
        APlanet::Begin();

        GravityWellComp = GAMEWORLD->NewComp<GSphereGravityWellComp>(std::string("SpherePlanetGravityWellComp"));
        AttachComp(this, GravityWellComp);
        GravityWellComps.push_back(GravityWellComp);

        ShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("SpherePlanetShapeComp"));
        AttachComp(PhysicalComp, ShapeComp);
        PhysicalComp->AddShape(ShapeComp);
    }

    void ASpherePlanet::Initialize(float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color)
    {
        APlanet::Initialize(Mass, Velocity);

        ShapeComp->Initialize(SurfaceRadius, true, Color, true);
        GravityWellComp->Initialize(GravityStrength, GravityReachRadius, math::MVector3(0.1,0.1,0.3));
    }

    void ASpherePlanet::Update(float deltaTime)
    {
        APlanet::Update(deltaTime);
    }
    void ASpherePlanet::Render()
    {
        APlanet::Render();
    }

};
