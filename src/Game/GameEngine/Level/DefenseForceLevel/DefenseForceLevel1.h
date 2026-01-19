#ifndef _GDEFENSEFORCELEVEL1_H
#define _GDEFENSEFORCELEVEL1_H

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
	class GDefenseForceLevel1 : public GGameLevel
	{
	private:

	public:
		GDefenseForceLevel1(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};
};

#endif //_GDEFENSEFORCELEVEL1_H

