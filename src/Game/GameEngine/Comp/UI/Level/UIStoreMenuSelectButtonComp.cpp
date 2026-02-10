#include "UIStoreMenuSelectButtonComp.h"

namespace ge
{
	void GUIStoreMenuSelectButtonComp::Initialize(math::MVector2 Position, GUICursorComp* CursorComp)
	{
		GUILevelSelectButtonComp::Initialize(Position, math::MVector2(250.0f, 60.0f), CursorComp);

		SetBaseText({ { "Store" } });
		SetParamText({ { "" } });
	}
}
