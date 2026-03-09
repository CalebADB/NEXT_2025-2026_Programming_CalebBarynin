#include "UIDefenseForcePhaseInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForcePhaseInfoComp::Begin()
	{
		GUIComp::Begin();

		BoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BoxComp");
		AttachComp(this, TextComp);

		TextComp = GAMEWORLD->NewComp<GUITextComp>("TextComp");
		AttachComp(this, TextComp);

	}
	void GUIDefenseForcePhaseInfoComp::Initialize(math::MVector2 Position, math::MVector2 Size, AMrBluey* MrBluey, GGameLevel* GameLevel)
	{
		this->MrBluey = MrBluey;
		this->GameLevel = GameLevel;

		BoxComp->Initialize(
			Position, // Position
			Size, // Size
			false, 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TextComp->Initialize(
			Position, // Position
			Size, // Size
			GLUT_BITMAP_HELVETICA_18, 6, 16, 5, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TextComp->SetBaseText(
			{ 
				{"Level: "} ,
				{""}
			}
		);
	}
	void GUIDefenseForcePhaseInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();
	}
	void GUIDefenseForcePhaseInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		TextComp->RenderUI();
	}
}