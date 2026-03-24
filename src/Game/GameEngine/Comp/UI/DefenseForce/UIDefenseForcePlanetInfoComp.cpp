#include "UIDefenseForceInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForcePlanetInfoComp::Begin()
	{
		GUIComp::Begin();

		PlanetNameTextComp = GAMEWORLD->NewComp<GUITextComp>("PlanetNameTextComp");
		AttachComp(this, PlanetNameTextComp);

		PlanetLockedTextComp = GAMEWORLD->NewComp<GUITextComp>("PlanetLockedTextComp");
		AttachComp(this, PlanetLockedTextComp);

		PlanetHealthBarComp = GAMEWORLD->NewComp<GUIScalarBarComp>("PlanetHealthBarComp");
		AttachComp(this, PlanetHealthBarComp);
	}

	void GUIDefenseForcePlanetInfoComp::Initialize(AMrBluey* MrBluey, ADefenseForcePlanet* DefenseForcePlanet, int Row, float Spacing, float Height, float NameTextLength, float HealthBarLength)
	{
		this->MrBluey = MrBluey;
		this->DefenseForcePlanet = DefenseForcePlanet;

		PlanetNameTextComp->Initialize(
			math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - Spacing - Height - Spacing - Height - 20.0f - (Row * (Spacing + Height))), // Position
			math::MVector2(NameTextLength, Height), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		PlanetLockedTextComp->Initialize(
			math::MVector2(20.0f + NameTextLength + Spacing, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - Spacing - Height - Spacing - Height - 20.0f - (Row * (Spacing + Height))), // Position
			math::MVector2(NameTextLength, Height), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		PlanetHealthBarComp->Initialize(
			math::MVector2(20.0f + NameTextLength + Spacing, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - Spacing - Height - Spacing - Height - 20.0f - (Row * (Spacing + Height))), // Position
			math::MVector2(HealthBarLength, Height), // Size
			false, math::MVector3(0.8f, 0.4f, 0.0f), // Bar
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);


		PlanetNameTextComp->SetBaseText({ {DefenseForcePlanet->GetGameName(), " Health:"}});

		PlanetNameTextComp->SetParamText({ {"", ""}});

		PlanetLockedTextComp->SetBaseText({ {""} });

		PlanetLockedTextComp->SetParamText({ {""} });
	}

	void GUIDefenseForcePlanetInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		if (DefenseForcePlanet->GetIsUnlocked())
		{
			PlanetHealthBarComp->SetScalar(DefenseForcePlanet->GetHealth() / DefenseForcePlanet->GetBaseHealth());
		}
		else
		{
			PlanetLockedTextComp->SetParamText(DefenseForcePlanet->GetPlanetUnlockParamText());
		}

	}

	void GUIDefenseForcePlanetInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		PlanetNameTextComp->RenderUI();

		if (DefenseForcePlanet->GetIsUnlocked())
		{
			PlanetHealthBarComp->RenderUI();
		}
		else
		{
			PlanetLockedTextComp->RenderUI();
		}
		
	}

	void GUIDefenseForcePlanetInfoComp::SetValues(float BaseHealth, float Health)
	{
		PlanetHealthBarComp->SetScalar(Health / BaseHealth);

	}
	bool GUIDefenseForcePlanetInfoComp::GetIsSamePlanet(ADefenseForcePlanet* DefenseForcePlanet)
	{
		if (this->DefenseForcePlanet == DefenseForcePlanet)
		{
			return true;
		}

		return false;
	}
}