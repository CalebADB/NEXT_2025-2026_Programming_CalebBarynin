#include "GolfBall.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void AGolfBall::Begin()
    {
        AProjectile::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfBallShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void AGolfBall::Initialize(math::MVector3 Velocity)
    {
        float Radius = 0.5f;
        AProjectile::Initialize(0.3f, Velocity, Radius);

        SphereShapeComp->Initialize(Radius, true, math::MVector3::GetColorWhite(), false);
    }

    void AGolfBall::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

        HandleLastPlanet();
    }
    void AGolfBall::Render()
    {
        AProjectile::Render();
    }
    APlanet* AGolfBall::GetLastPlanet()
    {        
        return LastPlanet;
    }
    void AGolfBall::SetLastPlanet(APlanet* Planet)
    {
        LastPlanet = Planet;
    }

    void AGolfBall::HandleLastPlanet()
    {
        GPlanetPhysicalComp* EmbarkedPlanetPhysicalComp = PlanetNavigationComp->GetEmbarkedPlanetPhysicalComp();
        if (EmbarkedPlanetPhysicalComp == nullptr)
        {
            return;
        }

        APlanet* EmbarkedPlanet = (APlanet*)(EmbarkedPlanetPhysicalComp->GetActorRoot());

        if (EmbarkedPlanet != nullptr)
        {
            LastPlanet = EmbarkedPlanet;
        }
    }
};
