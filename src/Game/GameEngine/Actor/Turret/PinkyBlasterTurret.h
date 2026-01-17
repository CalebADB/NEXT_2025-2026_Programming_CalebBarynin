#ifndef _APINKYBLASTERTURRET_H
#define _APINKYBLASTERTURRET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Turret/Turret.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Projectile/GolfBall.h"
#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

namespace ge
{
	class APinkyBlasterTurret : public ATurret
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;

		bool bIsBallHoled = false;

	public:
		APinkyBlasterTurret(const std::string& Name)
			:
			ATurret(Name)
		{
		};

		virtual void Begin();
		void Initialize(AGolfBall* GolfBall, ASpherePlanet* SpherePlanet, math::MVector3 Velocity);

	public:
		bool GetIsBallHoled() { return bIsBallHoled; };

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	private:
		void BuildPlanetOffset(float PlanetRadius);
	};
};

#endif //_APINKYBLASTERTURRET_H