#ifndef _GDEFENSEFORCEDEBUGLEVEL1_H
#define _GDEFENSEFORCEDEBUGLEVEL1_H

#include <map>

#include "GameEngine/Comp/Manager/Game/GameLevel.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"
#include "GameEngine/Actor/Trigger/GolfHole.h"

namespace ge
{		
	class GDefenseForceDebugLevel1 : public GGameLevel
	{
	private:

	public:
		GDefenseForceDebugLevel1(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};
};

#endif //_GDEFENSEFORCEDEBUGLEVEL1_H