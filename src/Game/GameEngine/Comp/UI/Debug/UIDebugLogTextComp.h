#ifndef _GUIDEBUGLOGTEXTCOMP_h
#define _GUIDEBUGLOGTEXTCOMP_h

#include "GameEngine/Comp/UI/Elements/UITextComp.h"

namespace ge
{

	class GUIDebugLogTextComp : public GUITextComp
	{
	private:
		int MaxDebugLogLines = 0;

	public:
		GUIDebugLogTextComp(const std::string& Name)
			:
			GUITextComp(Name)
		{
		};

		void Initialize(math::MVector2 Position, int MaxDebugLogLines);
	};
};

#endif //_GUIDEBUGLOGTEXTCOMP_h