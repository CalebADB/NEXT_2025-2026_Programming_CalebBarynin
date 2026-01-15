#ifndef _GUIOVERLAYCOMP_H
#define _GUIOVERLAYCOMP_H

#include <list>

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/UI/UIComp.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"
#include "GameEngine/Comp/UI/Debug/UIDebugLogComp.h"
#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Elements/UIScalarBarComp.h"
#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"



namespace ge
{
	class GUIOverlayComp : public GComp
	{
	protected:
		std::list<GUIComp*> UIComps;
		GUICursorComp* CursorComp = nullptr;
		GUIDebugLogComp* DebugLogComp = nullptr;

	public:
		GUIOverlayComp(const std::string& Name)
			:
			GComp(Name)
		{
		}

		virtual void Begin();

		virtual void UpdateOverlay(float deltaTime);
		virtual void RenderOverlay();
	};

	class GUIDebugOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BoxComp1 = nullptr;
		GUIBoxComp* BoxComp2 = nullptr;
		GUITextComp* TextComp1 = nullptr;
		GUIScalarBarComp* ScalarComp1 = nullptr;
		GUIButtonComp* ButtonComp1 = nullptr;

	public:
		GUIDebugOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize();
	};
};

#endif //_GUIOVERLAYCOMP_H