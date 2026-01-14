#include "UIBallInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void GUIBallInfoComp::Begin()
	{
		GUIComp::Begin();

		CarryingBallTextComp = GAMEWORLD->NewComp<GUITextComp>("CarryingBallTextComp");
		AttachComp(this, CarryingBallTextComp);
		ValidLaunchPlanetTextComp = GAMEWORLD->NewComp<GUITextComp>("ValidLaunchPlanetTextComp ");
		AttachComp(this, ValidLaunchPlanetTextComp);

		ThrowMagnitudeTextComp = GAMEWORLD->NewComp<GUITextComp>("ThrowMagnitudeTextComp");
		AttachComp(this, ThrowMagnitudeTextComp);

		ThrowMagnitudeBarComp = GAMEWORLD->NewComp<GUIScalarBarComp>("ThrowMagnitudeBarComp");
		AttachComp(this, ThrowMagnitudeBarComp);

	}
	void GUIBallInfoComp::Initialize(AWheatley* Wheatley)
	{
		this->Wheatley = Wheatley;
		MaxThrowMagnitude = Wheatley->GetMaxThrowMagnitude();

		CarryingBallTextComp->Initialize(
			math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - Height - 20.0f), // Position
			math::MVector2(120, Height), // Size
			GLUT_BITMAP_HELVETICA_18, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		
		ValidLaunchPlanetTextComp->Initialize(
			math::MVector2(20.0f + 120.0f + Spacing, APP_INIT_WINDOW_HEIGHT - Height - 20.0f), // Position
			math::MVector2(180, Height), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		ThrowMagnitudeTextComp->Initialize(
			math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - 20.0f), // Position
			math::MVector2(120, Height), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		ThrowMagnitudeBarComp->Initialize(
			math::MVector2(20.0f + Spacing + 120, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - 20.0f), // Position
			math::MVector2(MaxThrowMagnitude * ThrowMagnitudeBarStretch, Height), // Size
			false, math::MVector3(0.8f, 0.4f, 0.0f), // Bar
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);


		CarryingBallTextComp->SetBaseText({ {"Carrying Ball: "} });
		ValidLaunchPlanetTextComp->SetBaseText({ {""} });
		ThrowMagnitudeTextComp->SetBaseText({ {"Throw Strength: "} });

		ThrowMagnitudeTextComp->SetParamText({ {""} });
	}

	void GUIBallInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		ThrowMagnitudeBarComp->SetScalar(Wheatley->GetThrowMagnitude() / MaxThrowMagnitude);

		SetValues(Wheatley->GetIsHoldingGolfBall(), Wheatley->GetIsOnValidLaunchPlanet());
	}

	void GUIBallInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		CarryingBallTextComp->RenderUI();
		if (bShouldRenderValidLaunchPlanetTextComp)
		{
			ValidLaunchPlanetTextComp->RenderUI();
		}
		ThrowMagnitudeTextComp->RenderUI();
		ThrowMagnitudeBarComp->RenderUI();
	}

	void GUIBallInfoComp::SetValues(bool bIsHoldingBall, bool bIsOnValidLaunchPlanet)
	{
		if (bIsHoldingBall)
		{
			CarryingBallTextComp->SetParamText({ {"YES"} });
			bShouldRenderValidLaunchPlanetTextComp = true;
		}
		else
		{
			CarryingBallTextComp->SetParamText({ {"NO"} });
			bShouldRenderValidLaunchPlanetTextComp = false;
		}
		
		if (bIsOnValidLaunchPlanet)
		{
			ValidLaunchPlanetTextComp->SetParamText({ {"Ball can launch off this planet!"} });
		}
		else
		{
			ValidLaunchPlanetTextComp->SetParamText({ {"Shoot ball from it's last planet..."} });
		}
	}
}