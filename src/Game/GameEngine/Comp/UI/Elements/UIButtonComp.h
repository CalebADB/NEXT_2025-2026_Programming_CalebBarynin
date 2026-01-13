#ifndef _GUIBUTTONCOMP_H
#define _GUIBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	enum struct EUIButtonState
	{
		Normal,
		Hover,
		Pressed,
		Inactive
	};

	class GUIButtonComp : public GUIComp
	{
	private:
		EUIButtonState ButtonState = EUIButtonState::Normal;

		math::MVector2 Size = math::MVector2::ZeroVector();

		GUITextComp* NormalTextComp = nullptr;
		GUITextComp* HoverTextComp = nullptr;
		GUITextComp* PressedTextComp = nullptr;
		GUITextComp* InactiveTextComp = nullptr;

		GUICursorComp* CursorComp = nullptr;
	public:
		GUIButtonComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();
		void Initialize(math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor);

		void UpdateUI();
		void RenderUI();

	public:
		void SetButtonActiveState(bool bIsActive);
		void SetBaseText(std::vector<std::vector<std::string>> BaseStrings);
		void SetParamText(std::vector<std::vector<std::string>> ParamStrings);

	protected:
		virtual void Trigger();

	private:
		bool GetIsCursorInButton();
	};
};

#endif //_GUIBUTTONCOMP_H