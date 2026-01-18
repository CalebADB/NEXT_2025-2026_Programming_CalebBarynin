#include "Turret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ATurret::Begin()
    {
        AActor::Begin();

        MuzzleComp = GAMEWORLD->NewComp<GTurretMuzzleComp>(std::string("TurretMuzzleComp"));
        AttachComp(this, MuzzleComp);
    }
    void ATurret::Initialize(math::MVector3 MuzzleDisplacment, EBulletType BulletType, float ReloadPeriod, float ExitSpeed)
    {
        MuzzleComp->Initialize(BulletType, ReloadPeriod, ExitSpeed);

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


};
