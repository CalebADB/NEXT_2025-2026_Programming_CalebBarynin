#include "UIDefenseForceLevelInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForceLevelInfoComp::Begin()
	{
		GUIComp::Begin();

		TextComp = GAMEWORLD->NewComp<GUITextComp>("TextComp ");
		AttachComp(this, TextComp);

	}
	void GUIDefenseForceLevelInfoComp::Initialize(AMrBluey* MrBluey)
	{
		this->MrBluey = MrBluey;

		TextComp->Initialize(
			math::MVector2(APP_INIT_WINDOW_WIDTH - Width - Spacing , Spacing), // Position
			math::MVector2(Width, Height), // Size
			GLUT_BITMAP_HELVETICA_18, 6, 16, 5, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TextComp->SetBaseText(
			{ 
				{"Goal Par: ", "/"} ,
				{"Goal Time: ", "/"}
			}
		);
	}
	void GUIDefenseForceLevelInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		SetValues(0, 0, 0.0f, 0.0f);
	}
	void GUIDefenseForceLevelInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		//TextComp->RenderUI();
	}
	void GUIDefenseForceLevelInfoComp::SetValues(int Par, int ThrowCount, float GameTime, float GoalTime)
	{
		TextComp->SetParamText(
			{
				{std::to_string(Par), std::to_string(ThrowCount)},
				{std::to_string((int) GameTime), std::to_string((int)GoalTime)}
			}
		);

	}
}