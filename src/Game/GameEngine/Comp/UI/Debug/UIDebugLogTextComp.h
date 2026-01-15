#ifndef _GUIDEBUGLOGTEXTCOMP_h
#define _GUIDEBUGLOGTEXTCOMP_h

#include <string>

#include "GameEngine/Comp/UI/Elements/UITextComp.h"

namespace ge
{
	class GUIDebugLogTextComp : public GUITextComp
	{
	private:
		float RemainingLifeTime = 0.0f;

	public:
		GUIDebugLogTextComp(const std::string& Name)
			:
			GUITextComp(Name)
		{
		};

		void Initialize(std::string LogText, float LifeTime);

	public:
		void UpdateTime(float deltaTime);
		float GetRemainingLifeTime();
	};
};

#endif //_GUIDEBUGLOGTEXTCOMP_h