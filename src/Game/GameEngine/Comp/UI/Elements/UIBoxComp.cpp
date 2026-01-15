#include "UIBoxComp.h"

namespace ge
{
	void GUIBoxComp::Initialize(math::MVector2 Position, math::MVector2 Size, bool FlipX, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor, bool bShouldNotchCorner)
	{
		GUIComp::Initialize(Position);

		this->Size = Size;
		this->FlipX = FlipX;
		this->BorderThickness = BorderThickness;
		this->BorderColor = BorderColor;
		this->bIsFilled = bIsFilled;
		this->FillColor = FillColor;
		this->bShouldNotchCorner = bShouldNotchCorner;
	}

	void GUIBoxComp::RenderUI()
	{
		if (bIsFilled)
		{
			DrawFill();
		}

		DrawBorder();

		GUIComp::RenderUI();
	}
	void GUIBoxComp::SetSize(math::MVector2 Size)
	{
		this->Size = Size;
	}
	void GUIBoxComp::DrawBorder()
	{
		for (int BorderIdx = 0; BorderIdx < BorderThickness; BorderIdx++)
		{
			float FlipMultiplier = 1;
			if (FlipX)
			{
				FlipMultiplier = -1;
			}
			math::MVector2 Point1 = math::MVector2(Position.X + (BorderIdx * FlipMultiplier), Position.Y + BorderIdx - 1);
			math::MVector2 Point2 = math::MVector2(Position.X + (BorderIdx * FlipMultiplier), Position.Y + Size.Y - BorderIdx);
			math::MVector2 Point3 = math::MVector2(Position.X + ((Size.X - BorderIdx) * FlipMultiplier) + 1, Position.Y + BorderIdx - 1);
			math::MVector2 Point4 = math::MVector2(Position.X + ((Size.X - BorderIdx) * FlipMultiplier) + 1, Position.Y + Size.Y - BorderIdx);

			if (bShouldNotchCorner)
			{
				App::DrawLine(Point1.X, Point1.Y + 1, Point2.X, Point2.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point1.X + 1, Point1.Y, Point3.X, Point3.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point2.X, Point2.Y, Point4.X - 2, Point4.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point3.X, Point3.Y, Point4.X, Point4.Y - 2, BorderColor.X, BorderColor.Y, BorderColor.Z);
			}
			else if (!bShouldNotchCorner && FlipX)
			{
				App::DrawLine(Point1.X + 1, Point1.Y - 1, Point2.X + 1, Point2.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point1.X, Point1.Y, Point3.X - 1, Point3.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point2.X, Point2.Y, Point4.X - 1, Point4.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point3.X - 1, Point3.Y - 1, Point4.X - 1, Point4.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
			}
			else
			{
				App::DrawLine(Point1.X, Point1.Y - 1, Point2.X, Point2.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point1.X - 1, Point1.Y, Point3.X, Point3.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point2.X, Point2.Y, Point4.X, Point4.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
				App::DrawLine(Point3.X, Point3.Y, Point4.X, Point4.Y, BorderColor.X, BorderColor.Y, BorderColor.Z);
			}
		}
	}
	void GUIBoxComp::DrawFill()
	{		
		float FlipMultiplier = 1;
		if (FlipX)
		{
			FlipMultiplier = -1;
		}
		float Length = Size.X * FlipMultiplier;

		for (int FillIdx = 0; FillIdx < Size.Y; FillIdx++)
		{
			math::MVector2 Point1 = math::MVector2(Position.X, Position.Y + FillIdx);
			math::MVector2 Point2 = math::MVector2(Position.X + Length, Position.Y + FillIdx);

			App::DrawLine(Point1.X, Point1.Y, Point2.X, Point2.Y, FillColor.X, FillColor.Y, FillColor.Z);
		}
	}
}
