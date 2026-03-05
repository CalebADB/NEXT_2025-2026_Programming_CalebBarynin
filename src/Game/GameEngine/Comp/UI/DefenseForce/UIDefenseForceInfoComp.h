#ifndef _GUIDEFENSEFORCEINFOCOMP_H
#define _GUIDEFENSEFORCEINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Elements/UIScalarBarComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/DefenseForce/UIDefenseForcePlanetInfoComp.h"

namespace ge
{
	class GUIDefenseForceInfoComp : public GUIComp
	{
	private:
		GUITextComp* MrBlueyNameTextComp = nullptr;
		GUIScalarBarComp* MrBlueyHealthBarComp = nullptr;

		std::vector<GUIDefenseForcePlanetInfoComp*> PlanetInfoComps;

		float Spacing = 5.0f;
		float Height = 20.0f;

		float NameTextLength = 130.0f;
		float HealthBarLength = 150.0f;

		AMrBluey* MrBluey = nullptr;

	public:
		GUIDefenseForceInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(AMrBluey* MrBluey);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		void AddPlanetInfoComp(ADefenseForcePlanet* DefenseForcePlanet);
	};
};

#endif //_GUIDEFENSEFORCEINFOCOMP_H