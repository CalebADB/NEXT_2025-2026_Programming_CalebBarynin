#ifndef _GUISTOREMENUOVERLAYCOMP_H
#define _GUISTOREMENUOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Level/UITitleMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Store/Buy/UIFillFuelButtonComp.h"
#include "GameEngine/Comp/UI/Store/Buy/UIAddFuelButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeFuelTankButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeFuelEfficiencyButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeJetpackThrustButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeJumpThrustButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeArmThrustButtonComp.h"
#include "GameEngine/Comp/UI/Store/Upgrade/UIUpgradeArmWindUpSpeedButtonComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"


namespace ge
{
	class GUIStoreMenuOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BackgroundBoxComp = nullptr;

		GUIBoxComp* BackgroundTitleBoxComp = nullptr;
		GUIBoxComp* BackgroundBuyBoxComp = nullptr;
		GUIBoxComp* BackgroundUpgradeBoxComp = nullptr;

		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUITitleMenuSelectButtonComp* TitleMenuLevelSelectButtonComp = nullptr;

		GUIFillFuelButtonComp* FillFuelButtonComp = nullptr;
		GUIAddFuelButtonComp* AddFuelButtonComp = nullptr;

		GUIUpgradeFuelTankButtonComp* UpgradeFuelTankButtonComp = nullptr;
		GUIUpgradeFuelEfficiencyButtonComp* UpgradeFuelEfficiencyButtonComp = nullptr;
		GUIUpgradeJetpackThrustButtonComp* UpgradeJetpackThrustButtonComp = nullptr;
		GUIUpgradeJumpThrustButtonComp* UpgradeJumpThrustButtonComp = nullptr;
		GUIUpgradeArmThrustButtonComp* UpgradeArmThrustButtonComp = nullptr;
		GUIUpgradeArmWindUpSpeedButtonComp* UpgradeArmWindUpSpeedButtonComp = nullptr;

	public:
		GUIStoreMenuOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(AWheatley* Wheatley, GUILevelSelectButtonComp*& TitleMenuLevelSelectButtonCompPtr, GGameData* GameData);//float FuelPrice, float FuelTankUpgradePriceBase, float FuelTankUpgradePriceRate, float FuelTankStorageBase, float FuelTankUpgradeImprovementRate, int FuelTankUpgradeMaxVersion);

	private:
		void InitializeBackground();
	};
};

#endif //_GUISTOREMENUOVERLAYCOMP_H