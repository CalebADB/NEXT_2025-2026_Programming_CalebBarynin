#ifndef _GPROP_h
#define _GPROP_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"

namespace ge
{
	class AProp : public AActor
	{
	protected:
		GPropPhysicalComp* PhysicalComp = nullptr;

	public:
		GPlanetNavigationComp* PlanetNavigationComp = nullptr;

	public:
		AProp(const std::string& Name)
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

#endif //_GPROP_h