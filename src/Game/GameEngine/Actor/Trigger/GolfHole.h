#ifndef _AGOLFHOLE_h
#define _AGOLFHOLE_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Trigger/Trigger.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Projectile/GolfBall.h"
#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

namespace ge
{
	class AGolfHole : public ATrigger
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;

		bool bIsBallHoled = false;

	public:
		AGolfHole(const std::string& Name)
			:
			ATrigger(Name)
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

		void DebugFunc2020();
	};
};

#endif //_AGOLFHOLE_h