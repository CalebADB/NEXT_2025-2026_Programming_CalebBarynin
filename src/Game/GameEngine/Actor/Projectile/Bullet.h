#ifndef _ABULLET_H
#define _ABULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Projectile.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Planet/Planet.h"

namespace ge
{
	class ABullet : public AProjectile
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;
		APlanet* LastPlanet = nullptr;

	public:
		ABullet(const std::string& Name)
			:
			AProjectile(Name)
		{
		};

		virtual void Begin();
		void Initialize(math::MVector3 Velocity);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		APlanet* GetLastPlanet();
		void SetLastPlanet(APlanet* LastPlanet);

	private:
		void HandleLastPlanet();

	};
};

#endif //_ABULLET_H