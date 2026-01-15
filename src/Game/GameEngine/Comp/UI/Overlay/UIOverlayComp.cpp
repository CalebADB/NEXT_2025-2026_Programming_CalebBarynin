#include "UIOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIOverlayComp::Begin()
	{
		GComp::Begin();
	}

	void GUIOverlayComp::UpdateOverlay(float deltaTime)
	{
		if (CursorComp != nullptr)
		{
			CursorComp->UpdateUI();
		}

		if (DebugLogComp != nullptr)
		{
			DebugLogComp->UpdateTime(deltaTime);
		}

		for (GUIComp* UIComp : UIComps)
		{
			UIComp->UpdateUI();
		}
	}

	void GUIOverlayComp::RenderOverlay()
	{
		for (GUIComp* UIComp : UIComps)
		{
			UIComp->RenderUI();
		}

		if (CursorComp != nullptr)
		{
			CursorComp->RenderUI();
		}
	}

	void GUIDebugOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		CursorComp = GAMEWORLD->NewComp<GUICursorComp>("CursorComp");
		AttachComp(this, CursorComp);

		BoxComp1 = GAMEWORLD->NewComp<GUIBoxComp>("BoxComp1");
		UIComps.push_back(BoxComp1);
		AttachComp(this, BoxComp1);

		BoxComp2 = GAMEWORLD->NewComp<GUIBoxComp>("BoxComp2");
		UIComps.push_back(BoxComp2);
		AttachComp(this, BoxComp2);

		TextComp1 = GAMEWORLD->NewComp<GUITextComp>("TextComp1");
		UIComps.push_back(TextComp1);
		AttachComp(this, TextComp1);

		ScalarComp1 = GAMEWORLD->NewComp<GUIScalarBarComp>("ScalarComp1");
		UIComps.push_back(ScalarComp1);
		AttachComp(this, ScalarComp1);

		ButtonComp1 = GAMEWORLD->NewComp<GUIButtonComp>("ButtonComp1");
		UIComps.push_back(ButtonComp1);
		AttachComp(this, ButtonComp1);
	}
	void GUIDebugOverlayComp::Initialize()
	{
		BoxComp1->Initialize(math::MVector2(100.0f, 100.0f), math::MVector2(100.0f, 100.0f), false, 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f));
		BoxComp2->Initialize(math::MVector2(100.0f, 400.0f), math::MVector2(100.0f, 100.0f), false, 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f));
		TextComp1->Initialize(math::MVector2(250.0f, 400.0f), math::MVector2(100.0f, 100.0f), GLUT_BITMAP_HELVETICA_18, 5, 15, 3, 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f));
		ScalarComp1->Initialize(math::MVector2(400.0f, 400.0f), math::MVector2(100.0f, 100.0f), false, math::MVector3(0.8f, 0.4f, 0.0f), 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f));
		ButtonComp1->Initialize(math::MVector2(550.0f, 400.0f), math::MVector2(100.0f, 100.0f), CursorComp, GLUT_BITMAP_HELVETICA_18, 5, 15, 3, 3, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f));
		ScalarComp1->SetScalar(0.5f);
	}
}