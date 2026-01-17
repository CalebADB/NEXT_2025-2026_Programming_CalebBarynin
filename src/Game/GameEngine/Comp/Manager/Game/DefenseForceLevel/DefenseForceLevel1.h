#ifndef _GDEFENSEFORCELEVEL1_H
#define _GDEFENSEFORCELEVEL1_H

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
	class DefenseForceLevel1 : public GGameLevel
	{
	private:

	public:
		DefenseForceLevel1(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};
};

#endif //_GDEFENSEFORCELEVEL1_H