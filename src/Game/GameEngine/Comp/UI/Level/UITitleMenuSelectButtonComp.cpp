#include "UITitleMenuSelectButtonComp.h"

namespace ge
{
	void GUITitleMenuSelectButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp)
	{
		GUILevelSelectButtonComp::Initialize(Position, math::MVector2(150.0f, 50.0f), CursorComp);

		SetBaseText({ { "Main Menu" } });
		SetParamText({ { "" } });
	}
}
