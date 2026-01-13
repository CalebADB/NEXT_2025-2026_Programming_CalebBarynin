#ifndef _APLANET_H
#define _APLANET_H

#include <list>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/GravityWellComp.h"

namespace ge
{
	class APlanet : public AActor
	{
	protected:
		GPlanetPhysicalComp* PhysicalComp = nullptr;
		std::list<GGravityWellComp*> GravityWellComps;

	public:
		APlanet(const std::string& Name)
			:
			AActor(Name)
		{};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity);
		
		GPlanetPhysicalComp* GetPhysicalComp() const { return PhysicalComp; }


	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	};
};

#endif //_APLANET_H