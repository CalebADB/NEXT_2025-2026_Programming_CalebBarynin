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

    void ABullet::Initialize(float Radius, math::MVector3 Velocity)
    {
        this->Radius = Radius;
        AProjectile::Initialize(0.3f, Velocity, Radius);

        SphereShapeComp->Initialize(Radius, true, math::MVector3::GetColorWhite(), false);
    }

    void ABullet::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

    }
    void ABullet::Render()
    {
        AProjectile::Render();
    }
};
