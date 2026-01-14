#include "UIUpgradeArmThrustButtonComp.h"

namespace ge
{
	void GUIUpgradeArmThrustButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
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

		SetValues(GameData->Wheatley.ArmServosVersion, GameData->Wheatley.MaxThrowImpulse);
	}
	void GUIUpgradeArmThrustButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeArmServos(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}