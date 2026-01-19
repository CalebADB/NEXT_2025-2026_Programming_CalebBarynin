#include "UIAddFuelButtonComp.h"

namespace ge
{
	void GUIAddFuelButtonComp::Initialize(AMrBluey* MrBluey, GUICursorComp* CursorComp, float FuelPrice)
	{
		GUIStoreBuyButtonComp::Initialize(math::MVector2(260.0f, 475.0f), CursorComp);

		this->MrBluey = MrBluey;
		this->FuelPrice = FuelPrice;
	}
	void GUIAddFuelButtonComp::UpdateUI()
	{
		GUIStoreBuyButtonComp::UpdateUI();

		float MaxFuelLevel = MrBluey->GetMaxFuelLevel();
		float FuelLevel = MrBluey->GetFuelLevel();
		float FuelQuantity = std::fminf(MaxFuelLevel - FuelLevel, MaxFuelLevel * 0.1);

		GUIStoreBuyButtonComp::SetValues("10% Tank", FuelQuantity * FuelPrice, FuelLevel, MaxFuelLevel);
	}
	void GUIAddFuelButtonComp::Trigger()
	{
		GUIStoreBuyButtonComp::Trigger();
		float MaxFuelLevel = MrBluey->GetMaxFuelLevel();
		float FuelLevel = MrBluey->GetFuelLevel();
		float FuelQuantity = std::fminf(MaxFuelLevel - FuelLevel, MaxFuelLevel * 0.1);

		float Price = FuelPrice * FuelQuantity;
		if (Price > MrBluey->GetMoney())
		{
			return;
		}

		MrBluey->SpendMoney(Price);
		MrBluey->SetFuelLevel(MrBluey->GetFuelLevel() + FuelQuantity);
	}
}