#include "UIDebugLogTextComp.h"

namespace ge
{
	void GUIDebugLogTextComp::Initialize(std::string LogText, float LifeTime)
	{
		this->RemainingLifeTime = LifeTime;

		float Length = 175.0f;
		float Height = 30.0f;
		GUITextComp::Initialize(
			math::MVector2(APP_INIT_WINDOW_WIDTH - 20.0f - Length, APP_INIT_WINDOW_HEIGHT - 20.0f - Height), // Position
			math::MVector2(Length, Height), // Size
			GLUT_BITMAP_HELVETICA_10, 6, 16, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);
		
		SetIsBackgroundVisible(true);
		
		SetBaseText({ {LogText} });
		SetParamText({ {""} });
	}

	void GUIDebugLogTextComp::UpdateTime(float deltaTime)
	{
		RemainingLifeTime -= deltaTime;
	}

	float GUIDebugLogTextComp::GetRemainingLifeTime()
	{
		return RemainingLifeTime;
	}
}
