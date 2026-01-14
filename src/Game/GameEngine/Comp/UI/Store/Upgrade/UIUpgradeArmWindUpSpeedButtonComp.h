#ifndef _GUIUPGRADEARMWINDUPSPEEDBUTTONCOMP_H
#define _GUIUPGRADEARMWINDUPSPEEDBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreUpgradeButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIUpgradeArmWindUpSpeedButtonComp : public GUIStoreUpgradeButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		GGameData* GameData = nullptr;

	public:
		GUIUpgradeArmWindUpSpeedButtonComp(const std::string& Name)
			:
			GUIStoreUpgradeButtonComp(Name)
		{
		}

		void Initialize(AWheatley* Wheatley, GGameData* GameData, GUICursorComp* CursorComp);

		virtual void UpdateUI();

	protected:
		virtual void Trigger();
	};
}

#endif //_GUIUPGRADEARMWINDUPSPEEDBUTTONCOMP_H