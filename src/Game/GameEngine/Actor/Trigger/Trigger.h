#ifndef _GTRIGGERCOMP_h
#define _GTRIGGERCOMP_h

#include <vector>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Physics/PhysicalComp.h"

namespace ge
{
	class ATrigger : public AActor
	{
	private:
		bool bIsColliding = false;
		std::vector<GPhysicalComp*> MarkedPhysicalComps = {};
		std::vector<std::string> MarkedActorNames = {};

	protected:
		GTriggerPhysicalComp* PhysicalComp = nullptr;

	public:
		ATrigger(const std::string& Name)
			:
			AActor(Name)
		{
		};

		virtual void Begin();
		void Initialize(math::MVector3 Velocity);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		void ResetCollision();
		void AddMarkedPhysicalComps(GPhysicalComp* PhysicalComp);
		void AddMarkedActorNames(std::string ActorName);
		void CheckMarkedPhysicalComps(GPhysicalComp* PhysicalComp);
		bool GetIsColliding();

	};
};

#endif //_GTRIGGERCOMP_h