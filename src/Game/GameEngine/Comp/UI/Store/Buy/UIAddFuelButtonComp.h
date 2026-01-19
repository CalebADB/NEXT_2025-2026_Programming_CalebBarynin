#ifndef _GUIADDGASBUTTONCOMP_H
#define _GUIADDGASBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreBuyButtonComp.h"

#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIAddFuelButtonComp : public GUIStoreBuyButtonComp
	{
	private:
		AMrBluey* MrBluey = nullptr;
		float FuelPrice = 0.0f;

	public:
		GUIAddFuelButtonComp(const std::string& Name)
			:
			GUIStoreBuyButtonComp(Name)
		{
		}

		void Initialize(AMrBluey* MrBluey, GUICursorComp* CursorComp, float FuelPrice);

		virtual void UpdateUI();

	protected:
		virtual void Trigger();
	};
};

#endif //_GUIADDGASBUTTONCOMP_H