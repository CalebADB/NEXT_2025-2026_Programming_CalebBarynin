#include "Turret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ATurret::Begin()
    {
        ATrigger::Begin();

        ColliderComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("TurretColliderComp"));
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

        MuzzleComp->Initialize(BulletType, ReloadPeriod, ExitSpeed);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(MuzzleDisplacment);
        MuzzleComp->SetLocalTransformData(TransformData);

        bIsTurretInit = true;
    }

    void ATurret::Update(float deltaTime)
    {
        AActor::Update(deltaTime);

        if (!bIsTurretInit) return;

        HandleLifeTime(deltaTime);
    }

    void ATurret::Render()
    {
        AActor::Render();
    }

    void ATurret::SetGameEntityData(FGameEntityData GameEntityData)
    {
        PhysicalComp->GetGameEntityComp()->SetGameEntityData(GameEntityData);
    }

    void ATurret::HandleLifeTime(float deltaTime)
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
};
