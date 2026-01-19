#ifndef _GTURRET_H
#define _GTURRET_H

#include <vector>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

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


	class ATurret : public AActor
	{
	private:
		GTurretMuzzleComp* MuzzleComp = nullptr;

		EBulletType BulletType = EBulletType::Null;
		float ReloadPeriod = 0.0f;
		float ReloadingTime = 0.0f;

	protected:


	public:
		ATurret(const std::string& Name)
			:
			AActor(Name)
		{
		};

		virtual void Begin();
		void Initialize(math::MVector3 MuzzleDisplacment, EBulletType BulletType, float ReloadPeriod, float ExitSpeed);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:

	protected:


	private:



	};
};

#endif //_GTURRET_H