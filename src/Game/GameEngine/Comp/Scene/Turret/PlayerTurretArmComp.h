#ifndef _GPLAYERTURRETARMCOMP_H
#define _GPLAYERTURRETARMCOMP_H

#include "GameEngine/Comp/Scene/SceneComp.h"

namespace ge
{
	class GPlayerTurretArmComp : public GSceneComp
	{
	private:


	public:
		GPlayerTurretArmComp(const std::string& Name)
			:
			GSceneComp(Name)
		{
		}

	};
};

#endif //_GPLAYERTURRETARMCOMP_H