#include "Bullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABullet::Begin()
    {
        AProjectile::Begin();

        ColliderComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfBallShapeComp"));
        AttachComp(PhysicalComp, ColliderComp);
        PhysicalComp->AddShape(ColliderComp);
    }

    void ABullet::Initialize(float Mass, math::MVector3 Velocity, float Radius, float LifeTime)
    {
        this->LifeTime = LifeTime;

        AProjectile::Initialize(Mass, Velocity, Radius);

        ColliderComp->Initialize(Radius, false, math::MVector3::GetColorMagenta(), false);
    }

    void ABullet::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

        HandleLifeTime(deltaTime);
    }

    void ABullet::Render()
    {
        AProjectile::Render();
    }
    
    void ABullet::HandleLifeTime(float deltaTime)
    {
        LifeTime -= deltaTime;

        if (LifeTime < 0.0f)
        {
            this->Destroy();
        }
    }
};
