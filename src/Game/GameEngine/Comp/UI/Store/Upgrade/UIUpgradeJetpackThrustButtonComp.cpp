#include "UIUpgradeJetpackThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeJetpackThrustButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(1.0f, 1.0f), CursorComp, "Jetpack", "Space Thrust", 
			GameData->JetpackThrustBase,
			GameData->JetpackUpgradeMaxVersion,
			GameData->JetpackUpgradePriceRate,
			GameData->JetpackUpgradePriceBase,
			GameData->JetpackUpgradeImprovementRate);
	}
	void GUIUpgradeJetpackThrustButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->MrBluey.JetpackVersion, GameData->MrBluey.JetpackThrust);
	}
	void GUIUpgradeJetpackThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeJetpack(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}