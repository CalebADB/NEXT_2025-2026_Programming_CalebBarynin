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

    void ABullet::Initialize(ECollisionMask CollisionMask, float Mass, math::MVector3 Velocity, float ColliderRadius, float LifeTime)
    {
        this->LifeTime = LifeTime;

        AProjectile::Initialize(Mass, Velocity, ColliderRadius);

        ColliderComp->Initialize(ColliderRadius, B_SHOULD_DRAW_COLLIDER, math::MVector3::GetColorColliderMask(CollisionMask), false);
        ColliderComp->SetIsWireframe(true);
        PhysicalComp->SetCollisionMask(CollisionMask);
    }

    void ABullet::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

        if (PhysicalComp == nullptr)
        {
            return;
        }
        
        debug::Output(debug::EOutputType::ToScreenFrameLife_C, "PC1_%d ", PhysicalComp->DebugProjectilePhysicalComp());
        HandleLife(deltaTime);
    }

    void ABullet::Render()
    {
        AProjectile::Render();
    }

    void ABullet::SetGameEntityData(FGameEntityData GameEntityData)
    {
        this->GameEntityData = GameEntityData;
        PhysicalComp->SetHealth(GameEntityData.Health);
        PhysicalComp->SetDamage(GameEntityData.Damage);
    }
    
    void ABullet::HandleLife(float deltaTime)
    {
        LifeTime -= deltaTime;

        if (LifeTime < 0.0f)
        {
            Destroy();
        }
        //else if (PhysicalComp->GetHealth() <= 0.0f)
        //{
        //    Destroy();
        //}
    }
};
