#include "UIFillFuelButtonComp.h"

namespace ge
{
	void GUIFillFuelButtonComp::Initialize(AWheatley* Wheatley, GUICursorComp* CursorComp, float FuelPrice)
	{
		GUIStoreBuyButtonComp::Initialize(math::MVector2(60.0f, 475.0f), CursorComp);

		this->Wheatley = Wheatley;
		this->FuelPrice = FuelPrice;
	}
	void GUIFillFuelButtonComp::UpdateUI()
	{
		GUIStoreBuyButtonComp::UpdateUI();

		float MaxFuelLevel = Wheatley->GetMaxFuelLevel();
		float FuelLevel = Wheatley->GetFuelLevel();
		GUIStoreBuyButtonComp::SetValues("Full Tank", (MaxFuelLevel - FuelLevel) * FuelPrice, FuelLevel, MaxFuelLevel);
	}
	void GUIFillFuelButtonComp::Trigger()
	{
		GUIStoreBuyButtonComp::Trigger();
		float Price = FuelPrice * (Wheatley->GetMaxFuelLevel() - Wheatley->GetFuelLevel());
		if (Price > Wheatley->GetMoney())
		{
			return;
		}

		Wheatley->SpendMoney(Price);
		Wheatley->SetFuelLevel(Wheatley->GetMaxFuelLevel());
	}
}