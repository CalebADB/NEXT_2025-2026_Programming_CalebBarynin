#ifndef _GUIUPGRADEFUELTANKBUTTONCOMP_H
#define _GUIUPGRADEFUELTANKBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreUpgradeButtonComp.h"

#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIUpgradeFuelTankButtonComp : public GUIStoreUpgradeButtonComp
	{
	private:
		AMrBluey* MrBluey = nullptr;
		GGameData* GameData = nullptr;

	public:
		GUIUpgradeFuelTankButtonComp(const std::string& Name)
			:
			GUIStoreUpgradeButtonComp(Name)
		{
		}

		void Initialize(AMrBluey* MrBluey, GGameData* GameData, GUICursorComp* CursorComp);

		virtual void UpdateUI();

	protected:
		virtual void Trigger();
	};
};

#endif //_GUIUPGRADEFUELTANKBUTTONCOMP_H