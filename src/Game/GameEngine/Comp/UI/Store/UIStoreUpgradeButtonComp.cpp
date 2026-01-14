#include "UIStoreUpgradeButtonComp.h"

namespace ge
{
	void GUIStoreUpgradeButtonComp::Initialize(
		math::MVector2 GridPosition, GUICursorComp* CursorComp, 
		std::string ItemTitle, std::string ItemFunction, 
		float ItemBaseCapacity, 
		int UpgradeMaxVersion,
		float UpgradePriceRate,
		float UpgradePriceBase,
		float UpgradeImprovementRate)
	{
		this->ItemTitle = ItemTitle;
		this->ItemFunction = ItemFunction;

		this->ItemBaseCapacity = ItemBaseCapacity;
		this->UpgradeMaxVersion = UpgradeMaxVersion;
		this->UpgradePriceRate = UpgradePriceRate;
		this->UpgradePriceBase = UpgradePriceBase;
		this->UpgradeImprovementRate = UpgradeImprovementRate;

		GUIStoreButtonComp::Initialize(GridOrigin + math::MVector2((GridPosition.X * Size.X) + ((GridPosition.X + 1) * Spacing), (GridPosition.Y * Size.Y) + ((GridPosition.Y + 1) * Spacing)), Size, CursorComp);

		std::vector<std::vector<std::string>> BaseStrings =
		{
			{"Buy: ", " Mark"},
			{"Price: "},
			{"Upgrade ", ": +", "%"},
			{"From ", " -> "},
		};

		SetBaseText(BaseStrings);
	}

	void GUIStoreUpgradeButtonComp::UpdateUI()
	{
		GUIStoreButtonComp::UpdateUI();

		if (ItemVersion == UpgradeMaxVersion)
		{
			SetButtonActiveState(false);
			return;
		}
	}

	void GUIStoreUpgradeButtonComp::SetValues(int ItemVersion, float ItemCapacity)// 
	{
		this->ItemVersion = ItemVersion;
		this->ItemCapacity = ItemCapacity;

		NewItemPrice = UpgradePriceBase * std::powf(UpgradePriceRate, ItemVersion);
		NewItemCapacity = ItemBaseCapacity + (ItemBaseCapacity * (ItemVersion * UpgradeImprovementRate));
		float NewItemCapacityImprovement = ((NewItemCapacity / ItemCapacity) - 1.0f) * 100.0f;

		std::string PriceString = std::to_string(NewItemPrice);
		size_t PriceDecimalPosition = PriceString.find('.');

		std::string NewItemCapacityImprovementString = std::to_string(NewItemCapacityImprovement);
		size_t NewItemCapacityImprovementDecimalPosition = NewItemCapacityImprovementString.find('.');
		
		std::string ItemCapacityString = std::to_string(ItemCapacity);
		size_t ItemValueDecimalPosition = ItemCapacityString.find('.');

		std::string NewItemCapacityString = std::to_string(NewItemCapacity);
		size_t NewItemCapacityDecimalPosition = NewItemCapacityString.find('.');

		std::vector<std::vector<std::string>> ParamStrings =
		{
			{ItemTitle, std::to_string(ItemVersion)},
			{PriceString.substr(0, PriceDecimalPosition + 3)},
			{ItemFunction, NewItemCapacityImprovementString.substr(0, NewItemCapacityImprovementDecimalPosition + 3), ""},
			{ItemCapacityString.substr(0, ItemValueDecimalPosition + 3), NewItemCapacityString.substr(0, NewItemCapacityDecimalPosition + 3)},
		};

		SetParamText(ParamStrings);
	}


}
