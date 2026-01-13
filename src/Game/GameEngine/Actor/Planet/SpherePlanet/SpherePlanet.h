#ifndef _ASPHEREPLANET_H
#define _ASPHEREPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/Planet.h"

#include "GameEngine/Comp/Physics/GravityWellComp.h"
#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	class ASpherePlanet : public APlanet
	{
	private:
		GSphereGravityWellComp* GravityWellComp = nullptr;
		GSphereShapeComp* ShapeComp = nullptr;

	public:
		ASpherePlanet(const std::string& Name)
			:
			APlanet(Name)
		{};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color);
	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		float GetRadius() const { return ShapeComp->GetRadius(); }
	};
};

#endif //_ASPHEREPLANET_H