#ifndef _GUIBOXCOMP_H
#define _GUIBOXCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

namespace ge
{
	class GUIBoxComp : public GUIComp
	{
	private:
		bool bIsFilled = true;

		math::MVector3 BorderColor = math::MVector3(1.0f, 0.0f, 1.0f);
		math::MVector3 FillColor = math::MVector3(1.0f, 0.5f, 1.0f);

		math::MVector2 Size = math::MVector2(100.0f, 50.0f);
		int BorderThickness = 1;
		bool FlipX = false;
		bool bShouldNotchCorner = true;
		 
	public:
		GUIBoxComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, math::MVector2 Size, bool FlipX, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor, bool bShouldNotchCorner = true);

		virtual void RenderUI();

	public:
		virtual void SetSize(math::MVector2 Size);

	private:
		void DrawBorder();
		void DrawFill();
	};
};

#endif //_GUIBOXCOMP_H