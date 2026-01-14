#include "UICollectGolfMoneyComp.h"

namespace ge
{
	void UICollectGolfMoneyComp::Initialize(AWheatley* Wheatley, math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor)
	{
		this->Wheatley = Wheatley;

		GUIButtonComp::Initialize(Position, Size, CursorComp, Font, TextBorderSpacing, TextHeight, TextSpacing, BorderThickness, BorderColor, bIsFilled, FillColor);
	}
	void UICollectGolfMoneyComp::SetMoney(float Money)
	{
		this->Money = Money;
	}

	void UICollectGolfMoneyComp::Trigger()
	{
		GUIButtonComp::Trigger();

		Wheatley->ReceiveMoney(Money);

		SetButtonActiveState(false);
	}
}