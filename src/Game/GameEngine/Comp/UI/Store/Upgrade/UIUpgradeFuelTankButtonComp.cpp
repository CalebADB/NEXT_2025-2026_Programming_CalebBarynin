#include "UIUpgradeFuelTankButtonComp.h"

namespace ge
{
	void GUIUpgradeFuelTankButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(0.0f, 1.0f), CursorComp, "Fuel Tank", "Storage",
			GameData->FuelTankStorageBase,
			GameData->FuelTankUpgradeMaxVersion,
			GameData->FuelTankUpgradePriceRate,
			GameData->FuelTankUpgradePriceBase,
			GameData->FuelTankUpgradeImprovementRate);
	}
	void GUIUpgradeFuelTankButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->MrBluey.FuelTankVersion, GameData->MrBluey.MaxFuelLevel);
	}
	void GUIUpgradeFuelTankButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeFuelTank(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}