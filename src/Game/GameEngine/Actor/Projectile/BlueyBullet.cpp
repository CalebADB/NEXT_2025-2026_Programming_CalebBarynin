#include "BlueyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueyBullet::Begin()
    {
        ABullet::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfBallShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void ABlueyBullet::Initialize(math::MVector3 Velocity)
    {
        float Radius = 0.5f;
        ABullet::Initialize(Velocity);

        SphereShapeComp->Initialize(Radius, true, math::MVector3::GetColorWhite(), false);
    }

    void ABlueyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);

        HandleLastPlanet();
    }
    void ABlueyBullet::Render()
    {
        ABullet::Render();
    }
    APlanet* ABlueyBullet::GetLastPlanet()
    {        
        return LastPlanet;
    }
    void ABlueyBullet::SetLastPlanet(APlanet* Planet)
    {
        LastPlanet = Planet;
    }

    void ABlueyBullet::HandleLastPlanet()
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
