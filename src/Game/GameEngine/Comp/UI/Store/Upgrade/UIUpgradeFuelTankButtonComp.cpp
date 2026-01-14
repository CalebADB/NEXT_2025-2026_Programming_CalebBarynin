#include "UIUpgradeFuelTankButtonComp.h"

namespace ge
{
	void GUIUpgradeFuelTankButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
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

		SetValues(GameData->Wheatley.FuelTankVersion, GameData->Wheatley.MaxFuelLevel);
	}
	void GUIUpgradeFuelTankButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeFuelTank(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}