#ifndef _GUISTOREBUYBUTTONCOMP_H
#define _GUISTOREBUYBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Store/UIStoreButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIStoreBuyButtonComp : public GUIStoreButtonComp
	{
	public:
		GUIStoreBuyButtonComp(const std::string& Name)
			:
			GUIStoreButtonComp(Name)
		{
		}

		void Initialize(math::MVector2 Position, GUICursorComp* CursorComp);

	public:
		void SetValues(std::string ItemTitle, float Price, float ItemValue, float NewItemValue);
	};
};

#endif //_GUISTOREBUYBUTTONCOMP_H