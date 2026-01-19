#include "Bullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABullet::Begin()
    {
        AProjectile::Begin();

        ColliderComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("BulletColliderComp"));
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

        bIsBulletInit = true;
    }

    void ABullet::Update(float deltaTime)
    {
        AProjectile::Update(deltaTime);

        if (!bIsBulletInit) return;

        HandleLifeTime(deltaTime);
    }

    void ABullet::Render()
    {
        AProjectile::Render();
    }

    void ABullet::SetGameEntityData(FGameEntityData GameEntityData)
    {
        PhysicalComp->GetGameEntityComp()->SetGameEntityData(GameEntityData);
    }

    void ABullet::HandleLifeTime(float deltaTime)
    {
        if (PhysicalComp->GetMass() < 0.001) return;

        //if (PhysicalComp->GetMass() < 0.001)
        //{
        //    debug::Output(debug::EOutputType::ToScreen, "Error: Broken PhysicalComp Frame");
        //    return;
        //}
        LifeTime -= deltaTime;

        if (LifeTime < 0.0f)
        {
            Destroy();
        }
        else 
        {
            GGameEntityComp* GameEntityComp = PhysicalComp->GetGameEntityComp();
            if (GameEntityComp == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: GameEntityComp is nullptr. How?");
            }
            else if (GameEntityComp->GetShouldBeDead())
            {
                Destroy();
            }
        }
    }
};
