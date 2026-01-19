#include "UIUpgradeJumpThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeJumpThrustButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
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

		SetValues(GameData->MrBluey.SpaceBootsVersion, GameData->MrBluey.JumpImpulse);
	}
	void GUIUpgradeJumpThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeSpaceBoots(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}