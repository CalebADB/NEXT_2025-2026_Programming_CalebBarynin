#include "UIMoneyTextComp.h"

namespace ge
{
	void GUIMoneyTextComp::Initialize(AWheatley* Wheatley)
	{
		this->Wheatley = Wheatley;

		float Length = 175.0f;
		float Height = 30.0f;
		GUITextComp::Initialize(
			math::MVector2(APP_INIT_WINDOW_WIDTH - 20.0f - Length, APP_INIT_WINDOW_HEIGHT - 20.0f - Height), // Position
			math::MVector2(Length, Height), // Size
			GLUT_BITMAP_HELVETICA_18, 6, 16, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		SetBaseText({ { "Money: "} });
	}

	void GUIMoneyTextComp::UpdateUI()
	{
		GUITextComp::UpdateUI();

		std::vector<std::vector<std::string>> ParamStrings = {};

		std::string MoneyCountString = std::to_string(Wheatley->GetMoney());
		size_t DecimalPosition = MoneyCountString.find('.');
		std::vector<std::string> ParamString = { MoneyCountString.substr(0, DecimalPosition + 3) };

		ParamStrings.push_back(ParamString);

		SetParamText(ParamStrings);
	}
}
