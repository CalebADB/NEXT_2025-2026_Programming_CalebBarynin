#ifndef _ABULLET_H
#define _ABULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Projectile.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"


namespace ge
{
	enum struct EBulletType
	{
		BlueyBlaster,
		BlueyShotgun,
		PinkyBlaster,
		PinkyShotgun,
		Null
	};

	class ABullet : public AProjectile
	{
	protected:
		FGameEntityData GameEntityData;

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
		void Initialize(ECollisionMask CollisionMask, float Mass, math::MVector3 Velocity, float ColliderRadius, float LifeTime = 10.0f);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		void SetGameEntityData(FGameEntityData GameEntityData);

	private:
		void HandleLife(float deltaTime);

	};
};

#endif //_ABULLET_H