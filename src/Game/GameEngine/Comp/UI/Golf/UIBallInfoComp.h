#ifndef _GUIBALLINFOCOMP_H
#define _GUIBALLINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Elements/UIScalarBarComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"

namespace ge
{
	class GUIBallInfoComp : public GUIComp
	{
	private:
		GUITextComp* CarryingBallTextComp = nullptr;
		GUITextComp* ValidLaunchPlanetTextComp = nullptr;

		GUITextComp* ThrowMagnitudeTextComp = nullptr;
		GUIScalarBarComp* ThrowMagnitudeBarComp = nullptr;

		bool bShouldRenderValidLaunchPlanetTextComp = false;

		float Spacing = 5.0f;
		float Height = 20.0f;

		float ThrowMagnitudeBarStretch = 4.0f;

		AWheatley* Wheatley = nullptr;
		float MaxThrowMagnitude = 1.0f;

	public:
		GUIBallInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(AWheatley* Wheatley);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		void SetValues(bool bIsHoldingBall, bool bIsOnValidLaunchPlanet);
	};
};

#endif //_GUIBALLINFOCOMP_H