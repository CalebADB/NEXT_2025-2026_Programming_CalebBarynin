#include "UIUpgradeFuelEfficiencyButtonComp.h"

namespace ge
{
	void GUIUpgradeFuelEfficiencyButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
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

		SetValues(GameData->MrBluey.FuelTankCPUVersion, GameData->MrBluey.FuelEfficiency);
	}
	void GUIUpgradeFuelEfficiencyButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeFuelTankCPU(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}