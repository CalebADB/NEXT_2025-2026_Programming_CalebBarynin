#ifndef _GUIDEFENSEFORCEMENUOVERLAYCOMP_H
#define _GUIDEFENSEFORCEMENUOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Level/UITitleMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIStoreMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIRestartDefenseForceLevelButtonComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UIWinScreenComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

namespace ge
{
	class GUIDefenseForceMenuOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BackgroundBoxComp = nullptr;

		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUITitleMenuSelectButtonComp* TitleMenuButtonComp = nullptr;
		GUIStoreMenuSelectButtonComp* StoreMenuButtonComp = nullptr;
		GUIRestartDefenseForceLevelButtonComp* RestartButtonComp = nullptr;

		GUIWinScreenComp* WinScreenComp = nullptr;

	public:
		GUIDefenseForceMenuOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(
			AMrBluey* MrBluey,
			GUILevelSelectButtonComp*& TitleMenuButtonCompPtr,
			GUILevelSelectButtonComp*& StoreMenuButtonCompPtr,
			GUILevelSelectButtonComp*& RestartButtonCompPtr
		);

	private:
		void InitializeBackground();

	};
};

#endif //_GUIOVERLAYCOMP_H