#include "Bullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABullet::Begin()
    {
        AProjectile::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfBallShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void ABullet::Initialize(math::MVector3 Velocity)
    {
        float Radius = 0.5f;
        AProjectile::Initialize(0.3f, Velocity, Radius);

        SphereShapeComp->Initialize(Radius, true, math::MVector3::GetColorWhite(), false);
    }

    void ABullet::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

        HandleLastPlanet();
    }
    void ABullet::Render()
    {
        AProjectile::Render();
    }
    APlanet* ABullet::GetLastPlanet()
    {        
        return LastPlanet;
    }
    void ABullet::SetLastPlanet(APlanet* Planet)
    {
        LastPlanet = Planet;
    }

    void ABullet::HandleLastPlanet()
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
