#ifndef _GDEFENSEFORCEDEBUGLEVEL2_H
#define _GDEFENSEFORCEDEBUGLEVEL2_H

#include <map>

#include "GameEngine/Level/GameLevel.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"
#include "GameEngine/Actor/Trigger/GolfHole.h"

namespace ge
{		
	class GDefenseForceDebugLevel2 : public GGameLevel
	{
	private:

	public:
		GDefenseForceDebugLevel2(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};
};

#endif //_GDEFENSEFORCEDEBUGLEVEL2_H