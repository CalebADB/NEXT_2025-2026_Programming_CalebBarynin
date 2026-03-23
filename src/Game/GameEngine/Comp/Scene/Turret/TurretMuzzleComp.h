#ifndef _GTURRETCOMP_H
#define _GTURRETCOMP_H

#include "GameEngine/Comp/Scene/SceneComp.h"

#include "GameEngine/Actor/Projectile/Bullet.h"

namespace ge
{
	class GTurretMuzzleComp : public GSceneComp
	{
	private:
		math::MVector3 MuzzleDirection = math::MVector3::UpVector();
		EBulletType BulletType = EBulletType::Null;
		float ReloadPeriod = 0.0f;
		float ExitSpeed = 0.0f;

		float ReloadingTime = 0.0f;
		bool bShouldFire = true;

	public:
		GTurretMuzzleComp(const std::string& Name)
			:
			GSceneComp(Name)
		{
		}
		void Initialize(math::MVector3 MuzzleDirection, EBulletType BulletType, float ReloadPeriod, float ExitSpeed);

	protected:
		virtual void Update(float deltaTime);

	public:
		void SetShouldFire(bool bShouldFire);

	protected:
		virtual void Fire();

	private:
		void HandleFiring(float deltaTime);

	};
};

#endif //_GTURRETCOMP_H