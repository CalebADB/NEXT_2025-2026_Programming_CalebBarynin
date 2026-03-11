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

		HandleBaseStrings();
		HandleParamStrings();
	}
	void GUIDefenseForcePhaseInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		TextComp->RenderUI();
	}

	void GUIDefenseForcePhaseInfoComp::HandleBaseStrings()
	{
		switch (GameLevel->GetDefenseForcePhaseStepType())
		{
		case EDefenseForcePhaseStepType::Preceeding:
		{
			TextComp->SetBaseText(
				{
					{ GameLevel->GetDefenseForcePhaseData().PreceedingBaseText },
					{"Preceeding Phase: ", "/"}
				});
			break;
		}
		case EDefenseForcePhaseStepType::Active:
		{
			std::vector<std::vector<std::string>> ParamStrings;

			ParamStrings.push_back(GameLevel->GetDefenseForcePhaseData().ActiveBaseText);

			if (GameLevel->GetDefenseForcePhaseData().PhaseEndTypes.size() == 0)
			{
				ParamStrings.push_back({ "No Phase End Type?" });
			}
			else
			{
				switch (GameLevel->GetDefenseForcePhaseData().PhaseEndTypes[0])
				{
				case EDefenseForcePhaseEndType::Timed:
				{
					ParamStrings.push_back({ "Time: ", "/"});
					break;
				}
				case EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed:
				{
					ParamStrings.push_back({ "Targets Remaining: ", "/" });
					break;
				}
				}

			}

			TextComp->SetBaseText(ParamStrings);
			break;
		}
		case EDefenseForcePhaseStepType::Proceeding:
		{
			TextComp->SetBaseText(
				{
					GameLevel->GetDefenseForcePhaseData().ProceedingBaseText,
					{"Proceeding Phase: ", "/"}
				});
			break;
		}
		}
	}
	
	void GUIDefenseForcePhaseInfoComp::HandleParamStrings()
	{
		switch (GameLevel->GetDefenseForcePhaseStepType())
		{
		case EDefenseForcePhaseStepType::Preceeding:
		{
			TextComp->SetParamText(
				{
					{ "" },
					{ std::to_string((int)GameLevel->GetPhaseStepTime()), std::to_string((int)GameLevel->GetDefenseForcePhaseData().PreceedingTime) }
				});
			break;
		}
		case EDefenseForcePhaseStepType::Active:
		{
			std::vector<std::vector<std::string>> ParamStrings;

			ParamStrings.push_back({ "" });

			if (GameLevel->GetDefenseForcePhaseData().PhaseEndTypes.size() == 0)
			{
				ParamStrings.push_back({ "No Phase End Type?" });
			}
			else
			{
				switch (GameLevel->GetDefenseForcePhaseData().PhaseEndTypes[0])
				{
				case EDefenseForcePhaseEndType::Timed:
				{
					ParamStrings.push_back({ std::to_string((int)GameLevel->GetPhaseStepTime()), std::to_string((int)GameLevel->GetDefenseForcePhaseData().AllottedTime) });
					break;
				}
				case EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed:
				{
					ParamStrings.push_back({ std::to_string(GameLevel->GetDefenseForcePhaseData().NumRemainingMrPinkyTargetActors), std::to_string(GameLevel->GetDefenseForcePhaseData().NumMrPinkyTargetActors) });
					break;
				}
				}

			}

			TextComp->SetParamText(ParamStrings);
			break;
		}
		case EDefenseForcePhaseStepType::Proceeding:
		{
			TextComp->SetParamText(
				{
					GameLevel->GetDefenseForcePhaseData().ProceedingBaseText,
					{ std::to_string((int)GameLevel->GetPhaseStepTime()), std::to_string((int)GameLevel->GetDefenseForcePhaseData().ProceedingTime) }
				});
			break;
		}
		}
	}
}