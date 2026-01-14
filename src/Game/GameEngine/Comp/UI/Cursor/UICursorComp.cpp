#include "UICursorComp.h"

namespace ge
{
	void GUICursorComp::UpdateUI()
	{
		App::GetMousePos(Position.X, Position.Y);
		Position.Y = APP_INIT_WINDOW_HEIGHT - Position.Y;

		GUIComp::UpdateUI();
	}
	void GUICursorComp::RenderUI()
	{
		DrawCursor();

		GUIComp::RenderUI();
	}
	math::MVector2 GUICursorComp::GetCursorPosition()
	{
		return Position;
	}
	void GUICursorComp::DrawCursor()
	{
		for (float theta = 0; theta < math::M_DEG90; theta += 0.1)
		{
			App::DrawLine(Position.X, Position.Y, Position.X + (10.0f * std::sinf(theta)), Position.Y - (10.0f * std::cosf(theta)), Color.X, Color.Y, Color.Z);
		}
	}
}
