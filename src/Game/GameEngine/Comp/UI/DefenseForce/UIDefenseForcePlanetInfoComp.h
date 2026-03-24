#ifndef _GUIDEFENSEFORCEPLANETINFOCOMP_H
#define _GUIDEFENSEFORCEPLANETINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Elements/UIScalarBarComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"

namespace ge
{
	class GUIDefenseForcePlanetInfoComp : public GUIComp
	{
	private:
		AMrBluey* MrBluey = nullptr;
		ADefenseForcePlanet* DefenseForcePlanet = nullptr;

		GUITextComp* PlanetNameTextComp = nullptr;
		GUITextComp* PlanetLockedTextComp = nullptr;
		GUIScalarBarComp* PlanetHealthBarComp = nullptr;

	public:
		GUIDefenseForcePlanetInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(AMrBluey* MrBluey, ADefenseForcePlanet* DefenseForcePlanet, int Row, float Spacing, float Height, float NameTextLength, float HealthBarLength);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		void SetValues(float BaseHealth, float Health);
		bool GetIsSamePlanet(ADefenseForcePlanet* DefenseForcePlanet);
	};
};

#endif //_GUIDEFENSEFORCEPLANETINFOCOMP_H