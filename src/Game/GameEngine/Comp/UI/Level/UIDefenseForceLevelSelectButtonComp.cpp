#include "UIDefenseForceLevelSelectButtonComp.h"

namespace ge
{
	void GUIDefenseForceLevelSelectButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp, int LevelNumber, int LevelReward)
	{
		GUILevelSelectButtonComp::Initialize(Position, math::MVector2(225.f, 375.0f), CursorComp);

		std::vector<std::vector<std::string>> BaseStrings =
		{
			{ "Level: " },
			{ "Base Reward: " }
		};
		std::vector<std::vector<std::string>> ParamStrings =
		{
			{std::to_string(LevelNumber)},
			{std::to_string(LevelReward)}
		};

		SetBaseText(BaseStrings);
		SetParamText(ParamStrings);

	}
}