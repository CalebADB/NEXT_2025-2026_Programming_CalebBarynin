#include "UIUpgradeArmThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeArmThrustButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(2.0f, 1.0f), CursorComp, "Arm Servos", "Max Wind-Up",
			GameData->ArmServosThrustBase,
			GameData->ArmServosUpgradeMaxVersion,
			GameData->ArmServosUpgradePriceRate,
			GameData->ArmServosUpgradePriceBase,
			GameData->ArmServosUpgradeImprovementRate);
	}
	void GUIUpgradeArmThrustButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->MrBluey.ArmServosVersion, GameData->MrBluey.MaxThrowImpulse);
	}
	void GUIUpgradeArmThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeArmServos(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}