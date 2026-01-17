#ifndef _ADEFENSEFORCEPLANET_H
#define _ADEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

namespace ge
{
	class ADefenseForcePlanet : public ASpherePlanet
	{
	private:
		GOrbitComp* OrbitComp = nullptr;

	public:
		ADefenseForcePlanet(const std::string& Name)
			:
			ASpherePlanet(Name)
		{
		};

		virtual void Begin();
		void Initialize(
			float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color, 
			float OrbitRadius, float OrbitAngularSpeed, float OrbitAngularDistance, math::MVector3 OrbitAxis
		);
	protected:
		virtual void Update(float deltaTime);

	};
};

#endif //_ADEFENSEFORCEPLANET_H