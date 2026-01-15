#include "UIManager.h"

namespace ge
{
	void GUIManagerComp::HandleUI(float deltaTime)
	{
		switch (InteractiveState)
		{
		case EUIInteractiveState::Interactive_Paused:
		case EUIInteractiveState::Interactive:
		{
			if (InteractiveOverlayComp != nullptr)
			{
				InteractiveOverlayComp->UpdateOverlay(deltaTime);
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (PassiveOverlayComp != nullptr)
			{
				PassiveOverlayComp->UpdateOverlay(deltaTime);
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
		if (InteractiveOverlayComp != nullptr)
		{
			InteractiveOverlayComp->Destroy();
		}
		InteractiveOverlayComp = nullptr;

		if (PassiveOverlayComp != nullptr)
		{
			PassiveOverlayComp->Destroy();
		}
		PassiveOverlayComp = nullptr;
	}

	void GUIManagerComp::SetInteractiveState(EUIInteractiveState InteractiveState)
	{
		this->InteractiveState = InteractiveState;
	}
}
