#include "UIUpgradeJetpackThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeJetpackThrustButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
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

		SetValues(GameData->Wheatley.JetpackVersion, GameData->Wheatley.JetpackThrust);
	}
	void GUIUpgradeJetpackThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeJetpack(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}