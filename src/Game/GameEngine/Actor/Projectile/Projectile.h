#ifndef _GPROJECTILE_h
#define _GPROJECTILE_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"

namespace ge
{
	class AProjectile : public AActor
	{
	public:
		GProjectilePhysicalComp* PhysicalComp = nullptr;

	public:
		GPlanetNavigationComp* PlanetNavigationComp = nullptr;

	public:
		AProjectile(const std::string& Name)
			:
			AActor(Name)
		{};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float GroundDisplacement);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	};
};

#endif //_GPROJECTILE_h