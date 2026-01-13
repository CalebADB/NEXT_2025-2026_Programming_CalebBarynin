#include "UIManager.h"

namespace ge
{
	void GUIManagerComp::UpdateUI()
	{
		switch (InteractiveState)
		{
		case EUIInteractiveState::Interactive_Paused:
		case EUIInteractiveState::Interactive:
		{
			if (InteractiveOverlayComp != nullptr)
			{
				InteractiveOverlayComp->UpdateOverlay();
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (PassiveOverlayComp != nullptr)
			{
				PassiveOverlayComp->UpdateOverlay();
			}
			break;
		}
		}
	}
	void GUIManagerComp::RenderUI()
	{
		switch (InteractiveState)
		{
		case EUIInteractiveState::Interactive_Paused:
		case EUIInteractiveState::Interactive:
		{
			if (InteractiveOverlayComp != nullptr)
			{
				InteractiveOverlayComp->RenderOverlay();
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (PassiveOverlayComp != nullptr)
			{
				PassiveOverlayComp->RenderOverlay();
			}
			break;
		}
		}

	}

	void GUIManagerComp::LoadOverlay(GUIOverlayComp* InteractiveOverlayComp, GUIOverlayComp* PassiveOverlayComp)
	{
		this->InteractiveOverlayComp = InteractiveOverlayComp;
		this->PassiveOverlayComp = PassiveOverlayComp;
	}

	void GUIManagerComp::UnloadOverlay()
	{
		InteractiveOverlayComp = nullptr;
		PassiveOverlayComp = nullptr;
	}

	void GUIManagerComp::SetInteractiveState(EUIInteractiveState InteractiveState)
	{
		this->InteractiveState = InteractiveState;
	}
}
