#ifndef _GUIGOLFLEVELINFOCOMP_H
#define _GUIGOLFLEVELINFOCOMP_H

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"

namespace ge
{
	class GUIGolfLevelInfoComp : public GUIComp
	{
	private:
		GUITextComp* TextComp = nullptr;

		AWheatley* Wheatley = nullptr;
		float Spacing = 20.0f;
		float Height = 60.0f;
		float Width = 150.0f;
	public:
		GUIGolfLevelInfoComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void Begin();
		void Initialize(AWheatley* Wheatley);

		virtual void UpdateUI();
		virtual void RenderUI();		

	public:
		void SetValues(int Par, int ThrowCount, float GameTime, float GoalTime);
	};
};

#endif //_GUIGOLFLEVELINFOCOMP_H