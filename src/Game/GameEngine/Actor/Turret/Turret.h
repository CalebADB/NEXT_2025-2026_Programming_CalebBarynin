#ifndef _GTURRET_H
#define _GTURRET_H

#include <vector>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Trigger/Trigger.h"

#include "GameEngine/Comp/Scene/Turret/TurretMuzzleComp.h"
#include "GameEngine/Actor/Projectile/Bullet.h"

namespace ge
{
	enum struct ETurretType
	{
		BlueyBlaster,
		PinkyBlaster,
		Null
	};


	class ATurret : public ATrigger
	{
	private:
		bool bIsTurretInit = false;

		GSphereShapeComp* ColliderComp = nullptr;

		GTurretMuzzleComp* MuzzleComp = nullptr;

		EBulletType BulletType = EBulletType::Null;
		float ReloadPeriod = 0.0f;
		float ReloadingTime = 0.0f;

	protected:


	public:
		ATurret(const std::string& Name)
			:
			ATrigger(Name)
		{
		};

		virtual void Begin();
		void Initialize(ECollisionMask CollisionMask, float ColliderRadius, math::MVector3 MuzzleDisplacment, EBulletType BulletType, float ReloadPeriod, float ExitSpeed);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

		void SetGameEntityData(FGameEntityData GameEntityData);

	public:

	private:
		void HandleLifeTime(float deltaTime);


	};
};

#endif //_GTURRET_H