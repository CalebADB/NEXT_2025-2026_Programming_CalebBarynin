#ifndef _GUILEVELSELECTBUTTONCOMP_H
#define _GUILEVELSELECTBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUILevelSelectButtonComp : public GUIButtonComp
	{
	private:
		bool bShouldChangeLevel = false;
	public:
		GUILevelSelectButtonComp(const std::string& Name)
			:
			GUIButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp);

	public:
		bool GetShouldChangeLevel() { return bShouldChangeLevel; };

	protected:
		virtual void Trigger();
	};
};

#endif //_GUILEVELSELECTBUTTONCOMP_H