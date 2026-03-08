#ifndef _GDEFENSEFORCEDEBUGLEVEL1_H
#define _GDEFENSEFORCEDEBUGLEVEL1_H

#include <map>

#include "GameEngine/Level/GameLevel.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/BrownDefenseForcePlanet.h"

namespace ge
{		
	class GDefenseForceDebugLevel1 : public GGameLevel
	{
	private:
		ABrownDefenseForcePlanet* BrownDefenseForcePlanet = nullptr;

	public:
		GDefenseForceDebugLevel1(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);

	protected:
		virtual void InitializePhaseData();
		virtual void BuildPhase();
	};
};

#endif //_GDEFENSEFORCEDEBUGLEVEL1_H