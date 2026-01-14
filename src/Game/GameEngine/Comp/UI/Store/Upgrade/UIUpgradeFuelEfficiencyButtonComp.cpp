#include "UIUpgradeFuelEfficiencyButtonComp.h"

namespace ge
{
	void GUIUpgradeFuelEfficiencyButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(0.0f, 0.0f), CursorComp, "Fuel Tank CPU", "Fuel Efficiency", 
			GameData->FuelTankCPUEfficiencyBase,
			GameData->FuelTankCPUUpgradeMaxVersion,
			GameData->FuelTankCPUUpgradePriceRate,
			GameData->FuelTankCPUUpgradePriceBase,
			GameData->FuelTankCPUUpgradeImprovementRate);
	}
	void GUIUpgradeFuelEfficiencyButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->Wheatley.FuelTankCPUVersion, GameData->Wheatley.FuelEfficiency);
	}
	void GUIUpgradeFuelEfficiencyButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeFuelTankCPU(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}