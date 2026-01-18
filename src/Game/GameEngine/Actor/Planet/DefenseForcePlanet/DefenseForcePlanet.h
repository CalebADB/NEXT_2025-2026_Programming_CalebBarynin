#ifndef _ADEFENSEFORCEPLANET_H
#define _ADEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class ADefenseForcePlanet : public ASpherePlanet
	{
	private:
		GTurretTrackComp* TurretTrackComp = nullptr;
		float TurretTrackDisplacement = 0.2f;

	public:
		ADefenseForcePlanet(const std::string& Name)
			:
			ASpherePlanet(Name)
		{
		};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color);

		GTurretTrackComp* GetTurretTrackComp();

	protected:
		virtual void Update(float deltaTime);

	};
};

#endif //_ADEFENSEFORCEPLANET_H