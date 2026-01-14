#ifndef _GUIUPGRADEFUELEFFICIENCYBUTTONCOMP_H
#define _GUIUPGRADEFUELEFFICIENCYBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreUpgradeButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIUpgradeFuelEfficiencyButtonComp : public GUIStoreUpgradeButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		GGameData* GameData = nullptr;

	public:
		GUIUpgradeFuelEfficiencyButtonComp(const std::string& Name)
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

#endif //_GUIUPGRADEFUELEFFICIENCYBUTTONCOMP_H