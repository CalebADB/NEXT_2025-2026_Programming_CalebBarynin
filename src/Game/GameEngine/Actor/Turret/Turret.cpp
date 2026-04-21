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


    }
    void ATurret::Initialize(ECollisionMask CollisionMask, float ColliderRadius, math::MVector3 MuzzleDisplacment, int NumMuzzle, float MuzzleSpacingDegree, EBulletType BulletType, float ReloadPeriod, float ExitSpeed)
    {
        ATrigger::Initialize(math::MVector3::ZeroVector());

        ColliderComp->Initialize(ColliderRadius, B_SHOULD_DRAW_COLLIDER, math::MVector3::GetColorColliderMask(CollisionMask), false);
        ColliderComp->SetIsWireframe(true);
        PhysicalComp->SetCollisionMask(CollisionMask);

        float MuzzleSpacing = MuzzleSpacingDegree * math::M_DEG_TO_RAD;
        float MuzzleOffset = -(MuzzleSpacing * (NumMuzzle - 1)) / 2;

        for (int Idx = 0; Idx < NumMuzzle; Idx++)
        {
            GTurretMuzzleComp* MuzzleComp = GAMEWORLD->NewComp<GTurretMuzzleComp>(std::string("TurretMuzzleComp"));
            AttachComp(this, MuzzleComp);
            math::MVector3 MuzzleDirection = MuzzleDisplacment.GetRotatedBy(math::MQuaternion::FromAxisAngle(math::MVector3::ForwardVector(), MuzzleOffset + (Idx * MuzzleSpacing)).GetNormalized()).GetNormalized();
            MuzzleComp->Initialize(MuzzleDirection, BulletType, ReloadPeriod, ExitSpeed);
            math::MTransformData TransformData = math::MTransformData::Identity();
            TransformData.Translate(MuzzleDirection * MuzzleDisplacment.GetMagnitude());
            MuzzleComp->SetLocalTransformData(TransformData);
        }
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
        PhysicalComp->SetBaseHealth(GameEntityData.Health);
        PhysicalComp->SetHealth(GameEntityData.Health);
        PhysicalComp->SetDamage(GameEntityData.Damage);
        PhysicalComp->SetReward(GameEntityData.Reward);
    }
};
