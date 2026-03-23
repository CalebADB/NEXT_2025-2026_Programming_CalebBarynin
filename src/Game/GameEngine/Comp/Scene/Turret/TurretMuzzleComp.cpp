#include "TurretMuzzleComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Projectile/BlueyBullet.h"
#include "GameEngine/Actor/Projectile/PinkyBullet.h"

namespace ge
{
	void GTurretMuzzleComp::Initialize(math::MVector3 MuzzleDirection, EBulletType BulletType, float ReloadPeriod, float ExitSpeed)
	{
        this->MuzzleDirection = MuzzleDirection;
        this->BulletType = BulletType;
        this->ReloadPeriod = ReloadPeriod;        
        this->ExitSpeed = ExitSpeed;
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
        case EBulletType::BlueyShotgun:
        case EBulletType::BlueyBlaster:
        {
            ABlueyBullet* Bullet = GAMEWORLD->SpawnActor<ABlueyBullet>(std::string("BlueyBullet"), GAMEWORLD, TransformData.Position, TransformData.Rotation);
            Bullet->Initialize(BulletVelocity);
            Bullet->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyBlasterBulletEntityData);
            break;
        }
        case EBulletType::PinkyShotgun:
        case EBulletType::PinkyBlaster:
        {
            APinkyBullet* Bullet = GAMEWORLD->SpawnActor<APinkyBullet>(std::string("PinkyBullet"), GAMEWORLD, TransformData.Position, TransformData.Rotation);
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

