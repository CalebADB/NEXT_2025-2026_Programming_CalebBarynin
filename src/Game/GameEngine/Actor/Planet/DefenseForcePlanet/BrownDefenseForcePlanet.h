#ifndef _ABROWNDEFENSEFORCEPLANET_H
#define _ABROWNDEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class ABrownDefenseForcePlanet : public ADefenseForcePlanet
	{
	private:


	public:
		ABrownDefenseForcePlanet(const std::string& Name)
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

#endif //_ABROWNDEFENSEFORCEPLANET_H