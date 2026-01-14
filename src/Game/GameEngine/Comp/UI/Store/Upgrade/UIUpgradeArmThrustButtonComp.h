#ifndef _GUIUPGRADEARMTHRUSTBUTTONCOMP_H
#define _GUIUPGRADEARMTHRUSTBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreUpgradeButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIUpgradeArmThrustButtonComp : public GUIStoreUpgradeButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		GGameData* GameData = nullptr;
	public:
		GUIUpgradeArmThrustButtonComp(const std::string& Name)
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

#endif //_GUIUPGRADEARMTHRUSTBUTTONCOMP_H