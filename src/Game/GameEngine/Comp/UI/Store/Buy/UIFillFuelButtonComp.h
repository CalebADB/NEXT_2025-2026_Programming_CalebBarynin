#ifndef _GUIFILLGASBUTTONCOMP_H
#define _GUIFILLGASBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreBuyButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIFillFuelButtonComp : public GUIStoreBuyButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		float FuelPrice = 0.0f;

	public:
		GUIFillFuelButtonComp(const std::string& Name)
			:
			GUIStoreBuyButtonComp(Name)
		{
		}

		void Initialize(AWheatley* Wheatley, GUICursorComp* CursorComp, float FuelPrice);

		virtual void UpdateUI();

	protected:
		virtual void Trigger();
	};
};

#endif //_GUIFILLGASBUTTONCOMP_H