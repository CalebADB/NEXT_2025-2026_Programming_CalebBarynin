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
		GSphereShapeComp* SphereShapeComp = nullptr;
		float Radius = 0.0f;

	public:
		ABullet(const std::string& Name)
			:
			AProjectile(Name)
		{
		};

		virtual void Begin();
		void Initialize(float Radius, math::MVector3 Velocity);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:

	private:


	};
};

#endif //_ABULLET_H