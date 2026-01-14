#include "UIButtonComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void GUIButtonComp::Begin()
	{
		GUIComp::Begin();

		NormalTextComp = GAMEWORLD->NewComp<GUITextComp>("NormalTextComp");
		AttachComp(this, NormalTextComp);
		HoverTextComp = GAMEWORLD->NewComp<GUITextComp>("HoverTextComp");
		AttachComp(this, HoverTextComp);
		PressedTextComp = GAMEWORLD->NewComp<GUITextComp>("PressedTextComp");
		AttachComp(this, PressedTextComp);
		InactiveTextComp = GAMEWORLD->NewComp<GUITextComp>("InactiveTextComp");
		AttachComp(this, InactiveTextComp);
	}
	void GUIButtonComp::Initialize(math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor)
	{
		GUIComp::Initialize(Position);

		this->CursorComp = CursorComp;
		this->Size = Size;

		NormalTextComp->Initialize(Position, Size, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor, bIsFilled, FillColor);
		HoverTextComp->Initialize(Position, Size, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor * 1.2f, bIsFilled, FillColor * 1.2f);
		PressedTextComp->Initialize(Position, Size, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor * 0.7f, bIsFilled, FillColor * 0.7f);
		InactiveTextComp->Initialize(Position, Size, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor * 0.4f, bIsFilled, FillColor * 0.4f);

		GUIComp::Initialize(Position);
	}
	void GUIButtonComp::UpdateUI()
	{
		switch (ButtonState)
		{
		case EUIButtonState::Normal:
		{
			if (GetIsCursorInButton())
			{
				ButtonState = EUIButtonState::Hover;
			}

			break;
		}
		case EUIButtonState::Hover:
		{
			if (!GetIsCursorInButton())
			{
				ButtonState = EUIButtonState::Normal;
			}
			else if (App::IsMousePressed(GLUT_LEFT_BUTTON))
			{
				ButtonState = EUIButtonState::Pressed;
			}

			break;
		}
		case EUIButtonState::Pressed
			:
		{
			if (!GetIsCursorInButton())
			{
				ButtonState = EUIButtonState::Normal;
			}
			else if (!App::IsMousePressed(GLUT_LEFT_BUTTON))
			{
				ButtonState = EUIButtonState::Hover;
				Trigger();
			}

			break;
		}
		}
	}
	void GUIButtonComp::RenderUI()
	{
		switch (ButtonState)
		{
		case EUIButtonState::Normal:
			NormalTextComp->RenderUI(); break;
		case EUIButtonState::Hover:
			HoverTextComp->RenderUI(); break;
		case EUIButtonState::Pressed:
			PressedTextComp->RenderUI(); break;
		case EUIButtonState::Inactive:
			InactiveTextComp->RenderUI(); break;
		}
	}
	void GUIButtonComp::SetButtonActiveState(bool bIsActive)
	{

		if (bIsActive)
		{
			ButtonState = EUIButtonState::Normal;
		}
		else
		{
			ButtonState = EUIButtonState::Inactive;
		}
	}
	void GUIButtonComp::SetBaseText(std::vector<std::vector<std::string>> BaseStrings)
	{
		NormalTextComp->SetBaseText(BaseStrings);
		HoverTextComp->SetBaseText(BaseStrings);
		PressedTextComp->SetBaseText(BaseStrings);
		InactiveTextComp->SetBaseText(BaseStrings);
	}
	void GUIButtonComp::SetParamText(std::vector<std::vector<std::string>> ParamStrings)
	{
		NormalTextComp->SetParamText(ParamStrings);
		HoverTextComp->SetParamText(ParamStrings);
		PressedTextComp->SetParamText(ParamStrings);
		InactiveTextComp->SetParamText(ParamStrings);
	}
	void GUIButtonComp::Trigger()
	{
		debug::Output(debug::EOutputType::Always, "BOOM");
	}
	bool GUIButtonComp::GetIsCursorInButton()
	{
		math::MVector2 CursorPosition = CursorComp->GetCursorPosition();
		if (CursorPosition.X > Position.X
			&&
			CursorPosition.X < Position.X + Size.X
			&&
			CursorPosition.Y > Position.Y
			&&
			CursorPosition.Y < Position.Y + Size.Y)
			{
			return true;
		}

		return false;
	}
}
