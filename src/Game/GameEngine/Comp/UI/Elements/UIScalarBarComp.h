#ifndef _GUISCALARBARCOMP_H
#define _GUISCALARBARCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"

namespace ge
{
	class GUIScalarBarComp : public GUIComp
	{
	private:
		GUIBoxComp* BoxBaseComp = nullptr;
		GUIBoxComp* BoxBorderComp = nullptr;

		math::MVector3 ScalarColor = math::MVector3(1.0f, 0.0f, 1.0f);
		float Scalar = 1.0f;
		math::MVector2 Size = math::MVector2(100.0f, 50.0f);
		bool FlipX = false;

	public:
		GUIScalarBarComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(math::MVector2 Position, math::MVector2 Size, bool Flip, math::MVector3 ScalarColor, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor, bool bShouldNotchCorner = true);

		virtual void RenderUI();

	public:
		void SetScalar(float Scalar);
		virtual void SetSize(math::MVector2 Size);

	private:
		void DrawFill();
	};
};

#endif //_GUISCALARBARCOMP_H