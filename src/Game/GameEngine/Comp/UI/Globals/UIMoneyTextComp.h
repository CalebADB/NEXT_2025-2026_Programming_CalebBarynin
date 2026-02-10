#ifndef _GUIMONEYTEXTCOMP_h
#define _GUIMONEYTEXTCOMP_h

#include "GameEngine/Comp/UI/Elements/UITextComp.h"

#include "GameEngine/Actor/Player/MrBluey.h"

namespace ge
{
	class GUIMoneyTextComp : public GUITextComp
	{
	private:
		AMrBluey* MrBluey = nullptr;

	public:
		GUIMoneyTextComp(const std::string& Name)
			:
			GUITextComp(Name)
		{
		};

		void Initialize(AMrBluey* MrBluey);

		virtual void UpdateUI();

	};
};

#endif //_GUIMONEYTEXTCOMP_h