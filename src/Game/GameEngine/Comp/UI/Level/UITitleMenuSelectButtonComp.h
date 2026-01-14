#ifndef _GUITITLEMENUSELECTBUTTONCOMP_H
#define _GUITITLEMENUSELECTBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUITitleMenuSelectButtonComp : public GUILevelSelectButtonComp
	{
	public:
		GUITitleMenuSelectButtonComp(const std::string& Name)
			:
			GUILevelSelectButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp);
	};
};

#endif //_GUILEVELSELECTBUTTONCOMP_H