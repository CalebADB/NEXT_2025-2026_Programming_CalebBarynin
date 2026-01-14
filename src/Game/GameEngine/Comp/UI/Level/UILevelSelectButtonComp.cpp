#include "UILevelSelectButtonComp.h"

namespace ge
{
	void GUILevelSelectButtonComp::Initialize(math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp)
	{
		GUIButtonComp::Initialize(
			Position, // Position
			Size, // Size
			CursorComp, // Cursor
			((void*)0x0008), 7, 15, 3, // Text
			5, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);
	}
	void GUILevelSelectButtonComp::Trigger()
	{
		bShouldChangeLevel = true;
	}
}
