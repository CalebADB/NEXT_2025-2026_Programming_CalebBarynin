#ifndef _APURPLEDEFENSEFORCEPLANET_H
#define _APURPLEDEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"

#include "GameEngine/Comp/Physics/OrbitComp.h"

#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class APurpleDefenseForcePlanet : public ADefenseForcePlanet
	{
	private:


	public:
		APurpleDefenseForcePlanet(const std::string& Name)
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

#endif //_APURPLEDEFENSEFORCEPLANET_H