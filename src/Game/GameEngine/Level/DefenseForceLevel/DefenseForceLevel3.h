#ifndef _GDEFENSEFORCELEVEL3_H
#define _GDEFENSEFORCELEVEL3_H

#include <map>

#include "GameEngine/Level/GameLevel.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/PurpleDefenseForcePlanet.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/BrownDefenseForcePlanet.h"
#include "GameEngine/Actor/Turret/PinkyBlasterTurret.h"
#include "GameEngine/Actor/Turret/PinkyShotgunTurret.h"

namespace ge
{
	class GDefenseForceLevel3 : public GGameLevel
	{
	private:
		APurpleDefenseForcePlanet* PurpleDefenseForcePlanet = nullptr;
		ABrownDefenseForcePlanet* BrownDefenseForcePlanet = nullptr;
		AMrBluey* MrBluey = nullptr;

	public:
		GDefenseForceLevel3(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);

	protected:
		virtual void InitializePhaseData();
		virtual void BuildPhase();

		virtual bool GetIsMrPinkyTargetsDestroyed();
	};
};

#endif //_GDEFENSEFORCELEVEL3_H

