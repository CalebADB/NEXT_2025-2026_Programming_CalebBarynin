#ifndef _GUIGOLFNAVOVERLAYCOMP_H
#define _GUIGOLFNAVOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Golf/UIBallInfoComp.h"
#include "GameEngine/Comp/UI/Golf/UIGolfLevelInfoComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"


namespace ge
{
	class GUIGolfNavOverlayComp : public GUIOverlayComp
	{
	private:
		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUIBallInfoComp* BallInfoComp = nullptr;
		GUIGolfLevelInfoComp* LevelInfoComp = nullptr;

	public:
		GUIGolfNavOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(AWheatley* Wheatley);
	};
};

#endif //_GUIOVERLAYCOMP_H