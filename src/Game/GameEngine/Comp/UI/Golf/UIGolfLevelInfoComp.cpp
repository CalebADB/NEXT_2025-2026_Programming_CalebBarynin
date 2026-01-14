#include "UIGolfLevelInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void GUIGolfLevelInfoComp::Begin()
	{
		GUIComp::Begin();

		TextComp = GAMEWORLD->NewComp<GUITextComp>("TextComp ");
		AttachComp(this, TextComp);

	}
	void GUIGolfLevelInfoComp::Initialize(AWheatley* Wheatley)
	{
		this->Wheatley = Wheatley;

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
	void GUIGolfLevelInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		SetValues(Wheatley->GetPar(), Wheatley->GetThrowCount(), Wheatley->GetLevelTime(), Wheatley->GetGoalTime());
	}
	void GUIGolfLevelInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		TextComp->RenderUI();
	}
	void GUIGolfLevelInfoComp::SetValues(int Par, int ThrowCount, float GameTime, float GoalTime)
	{
		TextComp->SetParamText(
			{
				{std::to_string(Par), std::to_string(ThrowCount)},
				{std::to_string((int) GameTime), std::to_string((int)GoalTime)}
			}
		);

	}
}