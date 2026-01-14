#include "UIAddFuelButtonComp.h"

namespace ge
{
	void GUIAddFuelButtonComp::Initialize(AWheatley* Wheatley, GUICursorComp* CursorComp, float FuelPrice)
	{
		GUIStoreBuyButtonComp::Initialize(math::MVector2(260.0f, 475.0f), CursorComp);

		this->Wheatley = Wheatley;
		this->FuelPrice = FuelPrice;
	}
	void GUIAddFuelButtonComp::UpdateUI()
	{
		GUIStoreBuyButtonComp::UpdateUI();

		float MaxFuelLevel = Wheatley->GetMaxFuelLevel();
		float FuelLevel = Wheatley->GetFuelLevel();
		float FuelQuantity = std::fminf(MaxFuelLevel - FuelLevel, MaxFuelLevel * 0.1);

		GUIStoreBuyButtonComp::SetValues("10% Tank", FuelQuantity * FuelPrice, FuelLevel, MaxFuelLevel);
	}
	void GUIAddFuelButtonComp::Trigger()
	{
		GUIStoreBuyButtonComp::Trigger();
		float MaxFuelLevel = Wheatley->GetMaxFuelLevel();
		float FuelLevel = Wheatley->GetFuelLevel();
		float FuelQuantity = std::fminf(MaxFuelLevel - FuelLevel, MaxFuelLevel * 0.1);

		float Price = FuelPrice * FuelQuantity;
		if (Price > Wheatley->GetMoney())
		{
			return;
		}

		Wheatley->SpendMoney(Price);
		Wheatley->SetFuelLevel(Wheatley->GetFuelLevel() + FuelQuantity);
	}
}