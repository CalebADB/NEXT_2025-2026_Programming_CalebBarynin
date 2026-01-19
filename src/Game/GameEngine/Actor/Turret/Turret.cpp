#include "Turret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ATurret::Begin()
    {
        ATrigger::Begin();

        ColliderComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("DefenseForceBallShapeComp"));
        AttachComp(PhysicalComp, ColliderComp);
        PhysicalComp->AddShape(ColliderComp);

        MuzzleComp = GAMEWORLD->NewComp<GTurretMuzzleComp>(std::string("TurretMuzzleComp"));
        AttachComp(this, MuzzleComp);
    }
    void ATurret::Initialize(ECollisionMask CollisionMask, float ColliderRadius, math::MVector3 MuzzleDisplacment, EBulletType BulletType, float ReloadPeriod, float ExitSpeed)
    {
        ATrigger::Initialize(math::MVector3::ZeroVector());

        ColliderComp->Initialize(ColliderRadius, B_SHOULD_DRAW_COLLIDER, math::MVector3::GetColorColliderMask(CollisionMask), false);
        ColliderComp->SetIsWireframe(true);
        PhysicalComp->SetCollisionMask(CollisionMask);

        MuzzleComp->Initialize(BulletType, ReloadPeriod, ExitSpeed, MuzzleDisplacment);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(MuzzleDisplacment);
        MuzzleComp->SetLocalTransformData(TransformData);
    }

    void ATurret::Update(float deltaTime)
    {
        AActor::Update(deltaTime);
    }
    void ATurret::Render()
    {
        AActor::Render();
    }

    void ATurret::SetGameEntityData(FGameEntityData GameEntityData)
    {
        this->GameEntityData = GameEntityData;
        PhysicalComp->SetHealth(GameEntityData.Health);
        PhysicalComp->SetDamage(GameEntityData.Damage);
        PhysicalComp->SetReward(GameEntityData.Reward);
    }
};
