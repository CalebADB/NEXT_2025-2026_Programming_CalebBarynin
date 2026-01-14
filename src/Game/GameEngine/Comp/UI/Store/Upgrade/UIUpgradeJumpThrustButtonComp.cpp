#include "UIUpgradeJumpThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeJumpThrustButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(1.0f, 0.0f), CursorComp, "Space Boots", "Jump Thrust", 
			GameData->SpaceBootsThrustBase,
			GameData->SpaceBootsUpgradeMaxVersion,
			GameData->SpaceBootsUpgradePriceRate,
			GameData->SpaceBootsUpgradePriceBase,
			GameData->SpaceBootsUpgradeImprovementRate);
	}
	void GUIUpgradeJumpThrustButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->Wheatley.SpaceBootsVersion, GameData->Wheatley.JumpImpulse);
	}
	void GUIUpgradeJumpThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeSpaceBoots(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}