#include "TurretMuzzleComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Projectile/BlueyBullet.h"
#include "GameEngine/Actor/Projectile/PinkyBullet.h"

namespace ge
{
	void GTurretMuzzleComp::Initialize(EBulletType BulletType, float ReloadPeriod, float ExitSpeed, math::MVector3 MuzzleDirection)
	{
        this->BulletType = BulletType;
        this->ReloadPeriod = ReloadPeriod;        
        this->ExitSpeed = ExitSpeed;
        this->MuzzleDirection = MuzzleDirection;
        ReloadingTime = ReloadPeriod;
	}

	void GTurretMuzzleComp::Update(float deltaTime)
	{
        GSceneComp::Update(deltaTime);

        HandleFiring(deltaTime);
	}

    void GTurretMuzzleComp::SetShouldFire(bool bShouldFire)
    {
        this->bShouldFire = bShouldFire;
    }

    void GTurretMuzzleComp::Fire()
    {
        math::MTransformData TransformData = GetGlobalTransformData();

        math::MVector3 BulletVelocity = (MuzzleDirection * ExitSpeed).GetRotatedBy(TransformData.Rotation);

        switch (BulletType)
        {
        case EBulletType::BlueyBlaster:
        {
            ABlueyBullet* Bullet = GAMEWORLD->SpawnActor<ABlueyBullet>(std::string("BlueyBlasterBullet"), GAMEWORLD, TransformData.Position, TransformData.Rotation);
            Bullet->Initialize(BulletVelocity);
            Bullet->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyBlasterBulletEntityData);
            break;
        }
        case EBulletType::PinkyBlaster:
        {
            APinkyBullet* Bullet = GAMEWORLD->SpawnActor<APinkyBullet>(std::string("PinkyBlasterBullet"), GAMEWORLD, TransformData.Position, TransformData.Rotation);
            Bullet->Initialize(BulletVelocity);
            Bullet->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->PinkyBlasterBulletEntityData);
            break;
        }
        }
    }

    void GTurretMuzzleComp::HandleFiring(float deltaTime)
    {
        if (!bShouldFire)
        {
            return;
        }
        ReloadingTime -= deltaTime;

        if (ReloadingTime < 0.0f)
        {
            Fire();
            ReloadingTime = ReloadPeriod;
        }
    }
}

