#ifndef _GUISTOREBUTTONCOMP_H
#define _GUISTOREBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIStoreButtonComp : public GUIButtonComp
	{
	public:
		GUIStoreButtonComp(const std::string& Name)
			:
			GUIButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp);
	};
};

#endif //_GUISTOREBUTTONCOMP_H