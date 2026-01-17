#include "PinkyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyBullet::Begin()
    {
        ABullet::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfBallShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void APinkyBullet::Initialize(math::MVector3 Velocity)
    {
        float Radius = 0.5f;
        ABullet::Initialize(Velocity);

        SphereShapeComp->Initialize(Radius, true, math::MVector3::GetColorWhite(), false);
    }

    void APinkyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);

        HandleLastPlanet();
    }
    void APinkyBullet::Render()
    {
        ABullet::Render();
    }
    APlanet* APinkyBullet::GetLastPlanet()
    {
        return LastPlanet;
    }
    void APinkyBullet::SetLastPlanet(APlanet* Planet)
    {
        LastPlanet = Planet;
    }

    void APinkyBullet::HandleLastPlanet()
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
