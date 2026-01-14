#ifndef _GUIRESTARTGOLFCOURSEBUTTONCOMP_H
#define _GUIRESTARTGOLFCOURSEBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIRestartGolfCourseButtonComp : public GUILevelSelectButtonComp
	{
	public:
		GUIRestartGolfCourseButtonComp(const std::string& Name)
			:
			GUILevelSelectButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp);
	};
};

#endif //_GUIRESTARTGOLFCOURSEBUTTONCOMP_H