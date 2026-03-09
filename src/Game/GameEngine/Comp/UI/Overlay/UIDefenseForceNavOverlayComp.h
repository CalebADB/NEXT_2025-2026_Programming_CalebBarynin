#ifndef _GUIDEFENSEFORCENAVOVERLAYCOMP_H
#define _GUIDEFENSEFORCENAVOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UIDefenseForceInfoComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UIDefenseForceLevelInfoComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Level/GameLevel.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"


namespace ge
{
	class GUIDefenseForceNavOverlayComp : public GUIOverlayComp
	{
	private:
		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUIDefenseForceInfoComp* DefenseForceInfoComp = nullptr;

		GUIDefenseForceLevelInfoComp* LevelInfoComp = nullptr;

	public:
		GUIDefenseForceNavOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(AMrBluey* MrBluey, GGameLevel* GameLevel);

	public:
		void AddPlanetInfoComp(ADefenseForcePlanet* DefenseForcePlanet);
	};
};

#endif //_GUIOVERLAYCOMP_H