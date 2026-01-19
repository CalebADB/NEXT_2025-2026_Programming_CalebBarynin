#ifndef _GUIRESTARTDefenseForceLevelBUTTONCOMP_H
#define _GUIRESTARTDefenseForceLevelBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIRestartDefenseForceLevelButtonComp : public GUILevelSelectButtonComp
	{
	public:
		GUIRestartDefenseForceLevelButtonComp(const std::string& Name)
			:
			GUILevelSelectButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp);
	};
};

#endif //_GUIRESTARTDefenseForceLevelBUTTONCOMP_H