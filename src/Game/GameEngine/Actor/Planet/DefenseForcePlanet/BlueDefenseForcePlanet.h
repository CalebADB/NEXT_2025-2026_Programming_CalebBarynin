#ifndef _ABLUEDEFENSEFORCEPLANET_H
#define _ABLUEDEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class ABlueDefenseForcePlanet : public ADefenseForcePlanet
	{
	private:


	public:
		ABlueDefenseForcePlanet(const std::string& Name)
			:
			ADefenseForcePlanet(Name)
		{
		};

		virtual void Begin();
		void Initialize();

	protected:
		virtual void Update(float deltaTime);

	};
};

#endif //_ABLUEDEFENSEFORCEPLANET_H