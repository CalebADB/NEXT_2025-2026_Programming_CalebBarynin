#include "UIScalarBarComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIScalarBarComp::Begin()
	{
		GUIComp::Begin();

		BoxBaseComp = GAMEWORLD->NewComp<GUIBoxComp>("UIBoxBaseComp");
		AttachComp(this, BoxBaseComp);
		BoxBorderComp = GAMEWORLD->NewComp<GUIBoxComp>("UIBoxBorderComp");
		AttachComp(this, BoxBorderComp);
	}
	void GUIScalarBarComp::Initialize(math::MVector2 Position, math::MVector2 Size, bool FlipX, math::MVector3 ScalarColor, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor, bool bShouldNotchCorner)
	{
		GUIComp::Initialize(Position);

		this->Size = Size;
		this->FlipX = FlipX;
		this->ScalarColor = ScalarColor;

		BoxBaseComp->Initialize(Position, Size, FlipX, BorderThickness, BorderColor, bIsFilled, FillColor, bShouldNotchCorner);
		BoxBorderComp->Initialize(Position, Size, FlipX, BorderThickness, BorderColor, false, FillColor, bShouldNotchCorner);
	}
	void GUIScalarBarComp::RenderUI()
	{
		BoxBaseComp->RenderUI();

		DrawFill();

		BoxBorderComp->RenderUI();

		GUIComp::RenderUI();
	}
	void GUIScalarBarComp::SetScalar(float Scalar)
	{
		this->Scalar = std::fmaxf(0.0f, std::fminf(Scalar, 1.0f));
	}
	void GUIScalarBarComp::SetSize(math::MVector2 Size)
	{
		this->Size = Size;

		BoxBaseComp->SetSize(Size);
		BoxBorderComp->SetSize(Size);
	}
	void GUIScalarBarComp::DrawFill()
	{
		float FlipMultiplier = 1;
		if (FlipX)
		{
			FlipMultiplier = -1;
		}

		float Length = Size.X * Scalar * FlipMultiplier;
		for (int FillIdx = 0; FillIdx < Size.Y; FillIdx++)
		{
			math::MVector2 Point1 = math::MVector2(Position.X, Position.Y + FillIdx);
			math::MVector2 Point2 = math::MVector2(Position.X + Length, Position.Y + FillIdx);

			App::DrawLine(Point1.X, Point1.Y, Point2.X, Point2.Y, ScalarColor.X, ScalarColor.Y, ScalarColor.Z);
		}
	}
}
