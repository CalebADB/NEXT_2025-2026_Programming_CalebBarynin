#include "UIFillFuelButtonComp.h"

namespace ge
{
	void GUIFillFuelButtonComp::Initialize(AMrBluey* MrBluey, GUICursorComp* CursorComp, float FuelPrice)
	{
		GUIStoreBuyButtonComp::Initialize(math::MVector2(60.0f, 475.0f), CursorComp);

		this->MrBluey = MrBluey;
		this->FuelPrice = FuelPrice;
	}
	void GUIFillFuelButtonComp::UpdateUI()
	{
		GUIStoreBuyButtonComp::UpdateUI();

		float MaxFuelLevel = MrBluey->GetMaxFuelLevel();
		float FuelLevel = MrBluey->GetFuelLevel();
		GUIStoreBuyButtonComp::SetValues("Full Tank", (MaxFuelLevel - FuelLevel) * FuelPrice, FuelLevel, MaxFuelLevel);
	}
	void GUIFillFuelButtonComp::Trigger()
	{
		GUIStoreBuyButtonComp::Trigger();
		float Price = FuelPrice * (MrBluey->GetMaxFuelLevel() - MrBluey->GetFuelLevel());
		if (Price > MrBluey->GetMoney())
		{
			return;
		}

		MrBluey->SpendMoney(Price);
		MrBluey->SetFuelLevel(MrBluey->GetMaxFuelLevel());
	}
}