#ifndef _GUIDEFENSEFORCEPHASEINFOCOMP_H
#define _GUIDEFENSEFORCEPHASEINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Level/GameLevel.h"

namespace ge
{
	class GUIDefenseForcePhaseInfoComp : public GUIComp
	{
	private:
		GUITextComp* TextComp = nullptr;

		AMrBluey* MrBluey = nullptr;
		GGameLevel* GameLevel = nullptr;

		float Spacing = 20.0f;
		float Height = 60.0f;
		float Width = 150.0f;
	public:
		GUIDefenseForcePhaseInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();
		void Initialize(math::MVector2 Position, math::MVector2 Size, AMrBluey* MrBluey, GGameLevel* GameLevel);

		virtual void UpdateUI();
		virtual void RenderUI();		

	private:
		void HandleBaseStrings();
		void HandleParamStrings();
	};
};

#endif //_GUIDEFENSEFORCEPHASEINFOCOMP_H