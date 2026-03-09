#ifndef _AGREENDEFENSEFORCEPLANET_H
#define _AGREENDEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class AGreenDefenseForcePlanet : public ADefenseForcePlanet
	{
	private:


	public:
		AGreenDefenseForcePlanet(const std::string& Name)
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

#endif //_AGREENDEFENSEFORCEPLANET_H