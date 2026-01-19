#include "UIUpgradeArmWindUpSpeedButtonComp.h"

namespace ge
{
	void GUIUpgradeArmWindUpSpeedButtonComp::Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;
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

		SetValues(GameData->MrBluey.ArmServosCPUVersion, GameData->MrBluey.WindUpRate);
	}
	void GUIUpgradeArmWindUpSpeedButtonComp::Trigger()
	{
		GUIStoreUpgradeButtonComp::Trigger();

		if (NewItemPrice > GameData->MrBluey.Money)
		{
			return;
		}

		MrBluey->UpgradeArmServosCPU(NewItemPrice, ItemVersion + 1, NewItemCapacity);
	}
}