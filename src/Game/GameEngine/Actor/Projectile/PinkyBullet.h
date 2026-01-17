#ifndef _APINKYBULLET_H
#define _APINKYBULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Bullet.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Planet/Planet.h"

namespace ge
{
	class APinkyBullet : public ABullet
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;
		APlanet* LastPlanet = nullptr;

	public:
		APinkyBullet(const std::string& Name)
			:
			ABullet(Name)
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

#endif //_APINKYBULLET_H