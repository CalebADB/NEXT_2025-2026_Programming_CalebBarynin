#include "UIUpgradeArmWindUpSpeedButtonComp.h"

namespace ge
{
	void GUIUpgradeArmWindUpSpeedButtonComp::Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->Wheatley = Wheatley;
		this->GameData = GameData;

		GUIStoreUpgradeButtonComp::Initialize(math::MVector2(2.0f, 0.0f), CursorComp, "Arm CPU", "Wind-Up Rate", 
			GameData->ArmServosCPUEfficiencyBase,
			GameData->ArmServosCPUUpgradeMaxVersion,
			GameData->ArmServosCPUUpgradePriceRate,
			GameData->ArmServosCPUUpgradePriceBase,
			GameData->ArmServosCPUUpgradeImprovementRate);
	}
	void GUIUpgradeArmWindUpSpeedButtonComp::UpdateUI()
	{
		GUIStoreUpgradeButtonComp::UpdateUI();

		SetValues(GameData->Wheatley.ArmServosCPUVersion, GameData->Wheatley.WindUpRate);
	}
	void GUIUpgradeArmWindUpSpeedButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->Wheatley.Money)
		{
			return;
		}

		Wheatley->UpgradeArmServosCPU(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}