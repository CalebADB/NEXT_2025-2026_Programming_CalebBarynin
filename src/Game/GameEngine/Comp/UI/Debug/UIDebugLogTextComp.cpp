#include "UIDebugLogTextComp.h"

namespace ge
{
	void GUIDebugLogTextComp::Initialize(math::MVector2 Position, int MaxDebugLogLines)
	{
		this->MaxDebugLogLines = MaxDebugLogLines;

		float Length = 175.0f;
		float Height = 30.0f;

		GUITextComp::Initialize(
			Position, // Position
			math::MVector2(Length, Height), // Size
			GLUT_BITMAP_HELVETICA_10, 6, 16, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		SetIsBackgroundVisible(false);

		std::vector<std::vector<std::string>> BaseStrings = { };
		for (int Idx = 0; Idx < MaxDebugLogLines; Idx++)
		{
			BaseStrings.push_back({ "" });
		}

		SetBaseText(BaseStrings);

		SetFormattedTextColor(math::MVector3::GetColorMagenta());
	}
}
