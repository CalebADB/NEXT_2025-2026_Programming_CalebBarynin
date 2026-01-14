#ifndef _GUIUPGRADEJETPACKTHRUSTBUTTONCOMP_H
#define _GUIUPGRADEJETPACKTHRUSTBUTTONCOMP_H

#include "GameEngine/Comp/UI/Store/UIStoreUpgradeButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIUpgradeJetpackThrustButtonComp : public GUIStoreUpgradeButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		GGameData* GameData = nullptr;

	public:
		GUIUpgradeJetpackThrustButtonComp(const std::string& Name)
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

#endif //_GUIUPGRADEJETPACKTHRUSTBUTTONCOMP_H