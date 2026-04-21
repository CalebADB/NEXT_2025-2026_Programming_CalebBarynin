#include "UIDefenseForceInfoComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForceInfoComp::Begin()
	{
		GUIComp::Begin();

		DefenseForcePhaseInfoComp = GAMEWORLD->NewComp<GUIDefenseForcePhaseInfoComp>("DefenseForcePhaseInfoComp");
		AttachComp(this, DefenseForcePhaseInfoComp);

		MrBlueyNameTextComp = GAMEWORLD->NewComp<GUITextComp>("MrBlueyNameTextComp");
		AttachComp(this, MrBlueyNameTextComp);
		MrBlueyHealthBarComp = GAMEWORLD->NewComp<GUIScalarBarComp>("MrBlueyHealthBarComp");
		AttachComp(this, MrBlueyHealthBarComp);
	}

	void GUIDefenseForceInfoComp::Initialize(AMrBluey* MrBluey, GGameLevel* GameLevel)
	{
		this->MrBluey = MrBluey;
		this->GameLevel = GameLevel;

		DefenseForcePhaseInfoComp->Initialize(
			math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - 20.0f), // Position
			math::MVector2(InfoBoxLength, Height + Spacing + Height), // Size
			MrBluey, // Text
			GameLevel // Box
		);

		MrBlueyNameTextComp->Initialize(
			math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - Spacing - Height - 20.0f), // Position
			math::MVector2(NameTextLength, Height), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		MrBlueyHealthBarComp->Initialize(
			math::MVector2(20.0f + NameTextLength + Spacing, APP_INIT_WINDOW_HEIGHT - Height - Spacing - Height - Spacing - Height - 20.0f), // Position
			math::MVector2(HealthBarLength, Height), // Size
			false, math::MVector3(0.8f, 0.4f, 0.0f), // Bar
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);


		MrBlueyNameTextComp->SetBaseText({ {MrBluey->GetGameName()," Health:"} });

		MrBlueyNameTextComp->SetParamText({ {"", ""}});
	}

	void GUIDefenseForceInfoComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		DefenseForcePhaseInfoComp->UpdateUI();
		//if (MrBluey->GetHealth() != MrBluey->GetBaseHealth())
		//{
		//	debug::Output(debug::EOutputType::Always, "Debug: Health_%f, BaseHealth_%f", MrBluey->GetHealth(), MrBluey->GetBaseHealth());
		//}
		MrBlueyHealthBarComp->SetScalar(MrBluey->GetHealth() / MrBluey->GetBaseHealth());

		for (GUIDefenseForcePlanetInfoComp* PlanetInfoComp : PlanetInfoComps)
		{
			PlanetInfoComp->UpdateUI();
		}
	}

	void GUIDefenseForceInfoComp::RenderUI()
	{
		GUIComp::RenderUI();

		DefenseForcePhaseInfoComp->RenderUI();
		MrBlueyNameTextComp->RenderUI();
		MrBlueyHealthBarComp->RenderUI();

		for (GUIDefenseForcePlanetInfoComp* PlanetInfoComp : PlanetInfoComps)
		{
			PlanetInfoComp->RenderUI();
		}
	}

	void GUIDefenseForceInfoComp::AddPlanetInfoComp(ADefenseForcePlanet* DefenseForcePlanet)
	{
		GUIDefenseForcePlanetInfoComp* PlanetInfoComp = GAMEWORLD->NewComp<GUIDefenseForcePlanetInfoComp>("PlanetInfoComp");
		AttachComp(this, PlanetInfoComp);

		PlanetInfoComp->Initialize(MrBluey, DefenseForcePlanet, PlanetInfoComps.size(), Spacing, Height, NameTextLength, HealthBarLength);

		PlanetInfoComps.push_back(PlanetInfoComp);
	}
	void GUIDefenseForceInfoComp::SetPlanetHealth(ADefenseForcePlanet* DefenseForcePlanet, float BaseHealth, float Health)
	{
		for (GUIDefenseForcePlanetInfoComp* PlanetInfoComp : PlanetInfoComps)
		{
			if (!PlanetInfoComp->GetIsSamePlanet(DefenseForcePlanet))
			{
				continue;
			}

			PlanetInfoComp->SetValues(BaseHealth, Health);
		}
	}
}