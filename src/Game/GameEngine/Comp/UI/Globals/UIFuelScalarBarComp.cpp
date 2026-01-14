#include "UIFuelScalarBarComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void GUIFuelScalarBarComp::Begin()
	{
		GUIScalarBarComp::Begin();

		FuelTitleTextComp = GAMEWORLD->NewComp<GUITextComp>("FuelTitleTextComp");
		AttachComp(this, FuelTitleTextComp);
	}
	void GUIFuelScalarBarComp::Initialize(AWheatley* Wheatley)
	{
		this->Wheatley = Wheatley;

		BarLength = Wheatley->GetMaxFuelLevel() * BarScale;
		
		GUIScalarBarComp::Initialize(
			math::MVector2(APP_INIT_WINDOW_WIDTH - 20.0f, APP_INIT_WINDOW_HEIGHT - BarHeight - 60.0f), // Position
			math::MVector2(BarLength, BarHeight), // Size
			true, math::MVector3(0.8f, 0.4f, 0.0f), // Bar
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		FuelTitleTextComp->Initialize(
			math::MVector2(APP_INIT_WINDOW_WIDTH - TitleLength - 10.0f - BarLength - 20.0f, APP_INIT_WINDOW_HEIGHT - BarHeight - 60.0f), // Position
			math::MVector2(TitleLength, BarHeight), // Size
			GLUT_BITMAP_HELVETICA_12, 3, 12, 3, // Text
			3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		;
		FuelTitleTextComp->SetBaseText({ {"Fuel"} });
		FuelTitleTextComp->SetParamText({ {""} });
	}
	void GUIFuelScalarBarComp::UpdateUI()
	{
		GUIScalarBarComp::UpdateUI();

		SetScalar(Wheatley->GetFuelLevelRatio());
		UpdateBarLength();

	}
	void GUIFuelScalarBarComp::RenderUI()
	{
		GUIScalarBarComp::RenderUI();

		FuelTitleTextComp->RenderUI();
	}
	void GUIFuelScalarBarComp::UpdateBarLength()
	{
		BarLength = Wheatley->GetMaxFuelLevel() * BarScale;
		SetSize(math::MVector2(BarLength, BarHeight));
	}
	void GUIFuelScalarBarComp::SetSize(math::MVector2 Size)
	{
		FuelTitleTextComp->SetPosition(math::MVector2(APP_INIT_WINDOW_WIDTH - TitleLength - 10.0f - BarLength - 20.0f, APP_INIT_WINDOW_HEIGHT - BarHeight - 60.0f));

		GUIScalarBarComp::SetSize(Size);
	}
}
