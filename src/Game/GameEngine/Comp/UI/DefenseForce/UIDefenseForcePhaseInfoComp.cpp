#include "UIDefenseForcePhaseInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForcePhaseInfoComp::Begin()
	{
		GUIComp::Begin();

		TextComp = GAMEWORLD->NewComp<GUITextComp>("TextComp");
		AttachComp(this, TextComp);

	}
	void GUIDefenseForcePhaseInfoComp::Initialize(math::MVector2 Position, math::MVector2 Size, AMrBluey* MrBluey, GGameLevel* GameLevel)
	{
		this->MrBluey = MrBluey;
		this->GameLevel = GameLevel;

		TextComp->Initialize(
			Position, // Position
			Size, // Size
			GLUT_BITMAP_HELVETICA_12, 6, 16, 5, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TextComp->SetBaseText(
			{ 
				{""} ,
				{""}
			}
		);
	}
	void GUIDefenseForcePhaseInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		switch (GameLevel->GetDefenseForcePhaseStepType())
		{
		case EDefenseForcePhaseStepType::Preceeding:
		{
			TextComp->SetParamText(
				{ 
					GameLevel->GetDefenseForcePhaseData().PreceedingBaseText, 
					{"Debug1"} 
				});
			break;
		}
		case EDefenseForcePhaseStepType::Active:
		{
			TextComp->SetParamText(
				{
					GameLevel->GetDefenseForcePhaseData().ActiveBaseText,
					{"Debug2"}
				});
			break;
		}
		case EDefenseForcePhaseStepType::Proceeding:
		{
			TextComp->SetParamText(
				{
					GameLevel->GetDefenseForcePhaseData().ProceedingBaseText,
					{"Debug3"}
				});
			break;
		}

		}
	}
	void GUIDefenseForcePhaseInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		TextComp->RenderUI();
	}
}