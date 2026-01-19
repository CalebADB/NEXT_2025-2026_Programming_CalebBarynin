#ifndef _GTURRETCOMP_H
#define _GTURRETCOMP_H

#include "GameEngine/Comp/Scene/SceneComp.h"

#include "GameEngine/Actor/Projectile/Bullet.h"

namespace ge
{
	class GTurretMuzzleComp : public GSceneComp
	{
	private:
		EBulletType BulletType = EBulletType::Null;
		float ReloadPeriod = 0.0f;
		float ExitSpeed = 0.0f;
		math::MVector3 MuzzleDirection = math::MVector3::UpVector();

		float ReloadingTime = 0.0f;
		bool bShouldFire = true;

	public:
		GTurretMuzzleComp(const std::string& Name)
			:
			GSceneComp(Name)
		{
		}
		void Initialize(EBulletType BulletType, float ReloadPeriod, float ExitSpeed, math::MVector3 MuzzleDirection = math::MVector3::UpVector());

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