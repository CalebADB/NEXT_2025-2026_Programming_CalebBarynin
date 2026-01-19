#ifndef _GPLAYERARMCOMP_H
#define _GPLAYERARMCOMP_H

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Planet/Planet.h"


namespace ge
{
	class GPlayerArmComp : public GComp
	{
	private:

	public:
		GPlayerArmComp(const std::string& Name)
			:
			GComp(Name)
		{
		}

	protected:
	};
};

#endif //_GPLAYERARMCOMP_H