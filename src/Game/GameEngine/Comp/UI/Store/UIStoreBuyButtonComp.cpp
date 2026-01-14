#include "UIStoreBuyButtonComp.h"

namespace ge
{
	void GUIStoreBuyButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp)
	{
		GUIStoreButtonComp::Initialize(Position, math::MVector2(150.0f, 70.0f), CursorComp);

		std::vector<std::vector<std::string>> BaseStrings =
		{
			{"Buy: "},
			{"Price: "},
			{"", " -> "},
		};

		SetBaseText(BaseStrings);
	}

	void GUIStoreBuyButtonComp::SetValues(std::string ItemTitle, float Price, float ItemValue, float NewItemValue)
	{
		std::string PriceString = std::to_string(Price);
		size_t PriceDecimalPosition = PriceString.find('.');

		std::string ItemValueString = std::to_string(ItemValue);
		size_t ItemValueDecimalPosition = ItemValueString.find('.');

		std::string NewItemValueString = std::to_string(NewItemValue);
		size_t NewItemValueDecimalPosition = NewItemValueString.find('.');

		std::vector<std::vector<std::string>> ParamStrings =
		{
			{ItemTitle},
			{PriceString.substr(0, PriceDecimalPosition + 3)},
			{ItemValueString.substr(0, ItemValueDecimalPosition + 3), NewItemValueString.substr(0, NewItemValueDecimalPosition + 3)},
		};

		SetParamText(ParamStrings);

	}

}
