#ifndef _GUIWINSCREENCOMP_H
#define _GUIWINSCREENCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/DefenseForce/UICollectDefenseForceMoneyComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIWinScreenComp : public GUIComp
	{
	private:
		GUIBoxComp* BackgroundComp = nullptr;

		GUITextComp* WinTextComp = nullptr;

		GUITextComp* CalculationTextComp = nullptr;

		UICollectDefenseForceMoneyComp* CollectMoneyButtonComp = nullptr;

		AMrBluey* MrBluey = nullptr;

		bool bIsMoneyCalculated = false;

		float Total = 0.0f;
 
	public:
		GUIWinScreenComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(AMrBluey* MrBluey, GUICursorComp* CursorComp);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		void SetValues();

	private:
		std::string ToMoneyString(float Money);
	};
};

#endif //_GUIWINSCREENCOMP_H