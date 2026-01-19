#include "UIRestartDefenseForceLevelButtonComp.h"

namespace ge
{
	void GUIRestartDefenseForceLevelButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp)
	{
		GUILevelSelectButtonComp::Initialize(Position, math::MVector2(100.0f, 50.0f), CursorComp);

		SetBaseText({ { "Restart" } });
		SetParamText({ { "" } });
	}
}