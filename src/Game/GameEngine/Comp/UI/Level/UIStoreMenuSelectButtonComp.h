#ifndef _GUISTOREMENUSELECTBUTTONCOMP_H
#define _GUISTOREMENUSELECTBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIStoreMenuSelectButtonComp : public GUILevelSelectButtonComp
	{
	public:
		GUIStoreMenuSelectButtonComp(const std::string& Name)
			:
			GUILevelSelectButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp);
	};
};

#endif //_GUISTOREMENUSELECTBUTTONCOMP_H