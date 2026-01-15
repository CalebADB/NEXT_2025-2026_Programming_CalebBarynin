#ifndef _GUITEXTCOMP_H
#define _GUITEXTCOMP_H

#include <vector>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"

namespace ge
{
	class GUITextComp : public GUIComp
	{
	private:
		GUIBoxComp* BoxComp = nullptr;

		math::MVector2 TextOffset = math::MVector2(0.0f, 0.0f);

		std::vector<std::vector<std::string>> BaseStrings = {};
		std::vector<std::vector<std::string>> ParamStrings = {};
		std::vector<std::vector<math::MVector3>> ParamColors = {};
		std::vector<std::string> FormattedStrings = {};

		void* Font = GLUT_BITMAP_HELVETICA_18;
		float TextBorderSpacing = 0;
		float TextHeight = 0;
		float TextSpacing = 0;
		math::MVector3 TextColor = math::MVector3::GetColorText();

		bool bIsBackgroundVisible = true;

	public:
		GUITextComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(math::MVector2 Position, math::MVector2 Size, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor);

		virtual void RenderUI();

	public:
		virtual void SetPosition(math::MVector2 Position);
		void SetBaseText(std::vector<std::vector<std::string>> BaseStrings);
		void SetParamText(std::vector<std::vector<std::string>> ParamStrings);
		void SetParamColor(std::vector<std::vector<math::MVector3>> ParamColors);

		virtual void SetIsBackgroundVisible(bool bIsBackgroundVisible);

	private:
		void BuildFormattedText();
		void DrawFormattedText();
	};
};

#endif //_GUITEXTCOMP_H