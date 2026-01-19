#ifndef _GUIDEFENSEFORCENAVOVERLAYCOMP_H
#define _GUIDEFENSEFORCENAVOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UIBallInfoComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UIDefenseForceLevelInfoComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"


namespace ge
{
	class GUIDefenseForceNavOverlayComp : public GUIOverlayComp
	{
	private:
		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUIBallInfoComp* BallInfoComp = nullptr;
		GUIDefenseForceLevelInfoComp* LevelInfoComp = nullptr;

	public:
		GUIDefenseForceNavOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(AMrBluey* MrBluey);
	};
};

#endif //_GUIOVERLAYCOMP_H