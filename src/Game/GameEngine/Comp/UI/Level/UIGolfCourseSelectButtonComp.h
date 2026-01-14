#ifndef _GUIGOLFCOURSESELECTBUTTONCOMP_H
#define _GUIGOLFCOURSESELECTBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIGolfCourseSelectButtonComp : public GUILevelSelectButtonComp
	{
	public:
		GUIGolfCourseSelectButtonComp(const std::string& Name)
			:
			GUILevelSelectButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp, int CourseNumber, int CourseReward);
	};
};

#endif //_GUILEVELSELECTBUTTONCOMP_H