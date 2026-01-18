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
		float ReloadingTime = 0.0f;

		float ExitSpeed = 0.0f;

	public:
		GTurretMuzzleComp(const std::string& Name)
			:
			GSceneComp(Name)
		{
		}
		void Initialize(EBulletType BulletType, float ReloadPeriod, float ExitSpeed);

	protected:
		virtual void Update(float deltaTime);

	public:

	protected:
		virtual void Fire();

	private:
		void HandleFiring(float deltaTime);

	};
};

#endif //_GTURRETCOMP_H