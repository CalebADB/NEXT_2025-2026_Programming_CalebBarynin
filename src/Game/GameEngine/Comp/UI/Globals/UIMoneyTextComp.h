#ifndef _GUIMONEYTEXTCOMP_h
#define _GUIMONEYTEXTCOMP_h

#include "GameEngine/Comp/UI/Elements/UITextComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIMoneyTextComp : public GUITextComp
	{
	private:
		AWheatley* Wheatley = nullptr;

	public:
		GUIMoneyTextComp(const std::string& Name)
			:
			GUITextComp(Name)
		{
		};

		void Initialize(AWheatley* Wheatley);

		virtual void UpdateUI();
	};
};

#endif //_GUIMONEYTEXTCOMP_h