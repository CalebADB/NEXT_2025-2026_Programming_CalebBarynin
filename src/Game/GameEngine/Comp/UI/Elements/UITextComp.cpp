#include "UITextComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUITextComp::Begin()
	{
		GUIComp::Begin();

		BoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BoxComp");
	}
	void GUITextComp::Initialize(math::MVector2 Position, math::MVector2 Size, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor)
	{
		GUIComp::Initialize(Position);

		this->Font = Font;
		this->TextBorderSpacing = TextBorderSpacing;
		this->TextHeight = TextHeight;
		this->TextSpacing = TextSpacing;

		TextOffset = math::MVector2(TextBorderSpacing, Size.Y - TextBorderSpacing - TextHeight);

		BoxComp->Initialize(Position, Size, false, BorderThickness, BorderColor, bIsFilled, FillColor);
	}
	void GUITextComp::RenderUI()
	{
		if (bIsBackgroundVisible)
		{
			BoxComp->RenderUI();
		}

		BuildFormattedText();
		DrawFormattedText();

		GUIComp::RenderUI();
	}
	void GUITextComp::SetPosition(math::MVector2 Position)
	{
		BoxComp->SetPosition(Position);

		GUIComp::SetPosition(Position);
	}
	void GUITextComp::SetBaseText(std::vector<std::vector<std::string>> BaseStrings)
	{
		this->BaseStrings.clear();
		this->BaseStrings = BaseStrings;
	}
	void GUITextComp::SetParamText(std::vector<std::vector<std::string>> ParamStrings)
	{
		this->ParamStrings.clear();
		this->ParamStrings = ParamStrings;
	}
	void GUITextComp::SetParamColor(std::vector<std::vector<math::MVector3>> ParamColors)
	{
		this->ParamColors.clear();
		this->ParamColors = ParamColors;
	}

	void GUITextComp::SetIsBackgroundVisible(bool bIsBackgroundVisible)
	{
		this->bIsBackgroundVisible = bIsBackgroundVisible;
	}

	void GUITextComp::BuildFormattedText()
	{
		FormattedStrings.clear();

		for (int ParamStringIdx = 0; ParamStringIdx < ParamStrings.size(); ParamStringIdx++)
		{
			std::string FormattedString = "";
			for (int ParamIdx = 0; ParamIdx < ParamStrings[ParamStringIdx].size(); ParamIdx++)
			{
				FormattedString += BaseStrings[ParamStringIdx][ParamIdx];
				FormattedString += ParamStrings[ParamStringIdx][ParamIdx];
			}

			FormattedStrings.push_back(FormattedString);
		}
	}
	void GUITextComp::DrawFormattedText()
	{		
		BuildFormattedText();

		for (int FormattedStringIdx = 0; FormattedStringIdx < FormattedStrings.size(); FormattedStringIdx++)
		{			
			App::Print(
				Position.X + TextOffset.X, 
				Position.Y + TextOffset.Y - (FormattedStringIdx * (TextSpacing + TextHeight)), 
				FormattedStrings[FormattedStringIdx].c_str(), 
				TextColor.X, TextColor.Y, TextColor.Z, 
				Font
			);
		}
	}
}
