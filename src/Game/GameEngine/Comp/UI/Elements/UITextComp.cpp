#include "UITextComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUITextComp::Begin()
	{
		GUIComp::Begin();

		BoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BoxComp");
		AttachComp(this, BoxComp);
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

	void GUITextComp::Destroy()
	{
		for (std::vector<std::string>& BaseLineStrings : BaseStrings)
		{
			BaseLineStrings.clear();
			BaseLineStrings.shrink_to_fit();
		}
		for (std::vector<std::string>& ParamLineStrings : ParamStrings)
		{
			ParamLineStrings.clear();
			ParamLineStrings.shrink_to_fit();
		}
		
		FormattedStrings.clear();
		FormattedStrings.shrink_to_fit();

		GUIComp::Destroy();
	}

	void GUITextComp::SetPosition(math::MVector2 Position)
	{
		BoxComp->SetPosition(Position);

		GUIComp::SetPosition(Position);
	}
	void GUITextComp::SetBaseText(const std::vector<std::vector<std::string>>& BaseStrings)
	{
		this->BaseStrings = std::move(BaseStrings);
	}
	void GUITextComp::SetParamText(const std::vector<std::vector<std::string>>& ParamStrings)
	{
		this->ParamStrings = std::move(ParamStrings);
	}
	void GUITextComp::SetFormattedTextColor(math::MVector3 TextColor)
	{
		this->TextColor = TextColor;
	}

	void GUITextComp::SetIsBackgroundVisible(bool bIsBackgroundVisible)
	{
		this->bIsBackgroundVisible = bIsBackgroundVisible;
	}

	void GUITextComp::BuildFormattedText()
	{
		FormattedStrings.clear();

		if (BaseStrings.size() < ParamStrings.size())
		{
			debug::Output(debug::Always, "Error: BaseStrings is smaller than ParamStrings");
			return;
		}

		for (int ParamStringIdx = 0; ParamStringIdx < ParamStrings.size(); ParamStringIdx++)
		{
			if (BaseStrings[ParamStringIdx].size() < ParamStrings[ParamStringIdx].size())
			{
				debug::Output(debug::Always, "Error: BaseString line is smaller than ParamString line");
				return;
			}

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
