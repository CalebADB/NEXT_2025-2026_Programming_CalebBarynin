#ifndef _ABULLET_H
#define _ABULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Projectile.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Planet/Planet.h"

namespace ge
{
	enum struct EBulletType
	{
		BlueyBlaster,
		Null
	};

	class ABullet : public AProjectile
	{
	private:
		GSphereShapeComp* ColliderComp = nullptr;

	public:
		ABullet(const std::string& Name)
			:
			AProjectile(Name)
		{
		};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float Radius);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:

	private:


	};
};

#endif //_ABULLET_H