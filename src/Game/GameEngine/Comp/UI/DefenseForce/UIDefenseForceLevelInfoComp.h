#ifndef _GUIDEFENSEFORCELEVELINFOCOMP_H
#define _GUIDEFENSEFORCELEVELINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"

namespace ge
{
	class GUIDefenseForceLevelInfoComp : public GUIComp
	{
	private:
		GUITextComp* TextComp = nullptr;

		AMrBluey* MrBluey = nullptr;
		float Spacing = 20.0f;
		float Height = 60.0f;
		float Width = 150.0f;
	public:
		GUIDefenseForceLevelInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();
		void Initialize(AMrBluey* MrBluey);

		virtual void UpdateUI();
		virtual void RenderUI();		

	public:
		void SetValues(int Par, int ThrowCount, float GameTime, float GoalTime);
	};
};

#endif //_GUIDEFENSEFORCELEVELINFOCOMP_H