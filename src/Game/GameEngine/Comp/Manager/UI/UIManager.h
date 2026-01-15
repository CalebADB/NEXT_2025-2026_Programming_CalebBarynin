#ifndef _GUIMANAGERCOMP_H
#define _GUIMANAGERCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Manager/Manager.h"

#include "GameEngine/Comp/Input/PlayerControllerComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

namespace ge
{
	enum struct EUIInteractiveState
	{
		Interactive,
		Passive,
		Null
	};

	class GUIManagerComp : public GManagerComp
	{
	private:
		EUIInteractiveState InteractiveState = EUIInteractiveState::Interactive;

		GUIOverlayComp* InteractiveOverlayComp = nullptr;
		GUIOverlayComp* PassiveOverlayComp = nullptr;

		math::MVector2 CursorPosition = math::MVector2::ZeroVector();

	public:
		GUIManagerComp(const std::string& Name)
			:
			GManagerComp(Name)
		{
		}

		void HandleUI(float deltaTime);
		void RenderUI();

	public:
		void LoadOverlay(GUIOverlayComp* InteractiveOverlayComp, GUIOverlayComp* PassiveOverlayComp, EUIInteractiveState UIInteractiveState = EUIInteractiveState::Interactive);
		void UnloadOverlay();
		void SetInteractiveState(EUIInteractiveState InteractiveState);
		bool GetIsValidInteractiveState(EUIInteractiveState InteractiveState);
	};
};

#endif //_GUIMANAGERCOMP_H