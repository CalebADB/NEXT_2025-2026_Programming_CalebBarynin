#ifndef _ABULLET_H
#define _ABULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Projectile.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"


namespace ge
{
	enum struct EBulletType
	{
		BlueyBlaster,
		PinkyBlaster,
		Null
	};

	class ABullet : public AProjectile
	{
	private:
		GSphereShapeComp* ColliderComp = nullptr;

		ECollisionMask CollisionMask = ECollisionMask::Null;
		float LifeTime = 0.0f;

	public:
		ABullet(const std::string& Name)
			:
			AProjectile(Name)
		{
		};

		virtual void Begin();
		void Initialize(ECollisionMask CollisionMask, float Mass, math::MVector3 Velocity, float ColliderRadius, float LifeTime = 15.0f);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:

	private:
		void HandleLifeTime(float deltaTime);

	};
};

#endif //_ABULLET_H