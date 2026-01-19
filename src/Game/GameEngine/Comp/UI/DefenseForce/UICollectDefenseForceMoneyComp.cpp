#include "UICollectDefenseForceMoneyComp.h"

namespace ge
{
	void UICollectDefenseForceMoneyComp::Initialize(AMrBluey* MrBluey, math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor)
	{
		this->MrBluey = MrBluey;

		GUIButtonComp::Initialize(Position, Size, CursorComp, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor, bIsFilled, FillColor);
	}
	void UICollectDefenseForceMoneyComp::SetMoney(float Money)
	{
		this->Money = Money;
	}

	void UICollectDefenseForceMoneyComp::Trigger()
	{
		GUIButtonComp::Trigger();

		MrBluey->ReceiveMoney(Money);

		SetButtonActiveState(false);
	}
}