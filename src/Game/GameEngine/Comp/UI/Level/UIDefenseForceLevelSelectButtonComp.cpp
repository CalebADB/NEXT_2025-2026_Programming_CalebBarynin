#include "UIDefenseForceLevelSelectButtonComp.h"

namespace ge
{
	void GUIDefenseForceLevelSelectButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp, int CourseNumber, int CourseReward)
	{
		GUILevelSelectButtonComp::Initialize(Position, math::MVector2(175.f, 75.0f), CursorComp);
		std::vector<std::vector<std::string>> BaseStrings =
		{
			{ "Course: " },
			{ "Base Reward: " }
		};
		std::vector<std::vector<std::string>> ParamStrings =
		{
			{std::to_string(CourseNumber)},
			{std::to_string(CourseReward)}
		};

		SetBaseText(BaseStrings);
		SetParamText(ParamStrings);

	}
}