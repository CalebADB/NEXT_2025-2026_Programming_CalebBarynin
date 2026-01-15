#include "UIManager.h"

namespace ge
{
	void GUIManagerComp::HandleUI(float deltaTime)
	{
		switch (InteractiveState)
		{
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
		default:
		{
			debug::Output(debug::EOutputType::Always, "Error: No valid InteractiveState");
			break;
		}
		}
	}

	void GUIManagerComp::RenderUI()
	{
		switch (InteractiveState)
		{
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
		default:
		{
			debug::Output(debug::EOutputType::Always, "Error: No valid InteractiveState");
			break;
		}
		}

	}

	void GUIManagerComp::LoadOverlay(GUIOverlayComp* InteractiveOverlayComp, GUIOverlayComp* PassiveOverlayComp, EUIInteractiveState InteractiveState)
	{
		this->InteractiveOverlayComp = InteractiveOverlayComp;
		this->PassiveOverlayComp = PassiveOverlayComp;
		this->InteractiveState = InteractiveState;

		switch (InteractiveState)
		{
		case EUIInteractiveState::Interactive:
		{
			if (InteractiveOverlayComp != nullptr)
			{
				break;
			}
			else if (PassiveOverlayComp != nullptr)
			{
				InteractiveState = EUIInteractiveState::Passive;
				debug::Output(debug::EOutputType::Always, "Warning: InteractiveOverlayComp was nullptr. PassiveOverlayComp used instead");
			}
			else
			{
				debug::Output(debug::EOutputType::Always, "Error: All OverlayComps were nullptr");
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (PassiveOverlayComp != nullptr)
			{
				break;
			}
			else if (InteractiveOverlayComp != nullptr)
			{
				InteractiveState = EUIInteractiveState::Interactive;
				debug::Output(debug::EOutputType::Always, "Warning: PassiveOverlayComp was nullptr. InteractiveOverlayComp used instead");
			}
			else
			{
				debug::Output(debug::EOutputType::Always, "Error: All OverlayComps were nullptr");
			}
			break;
			break;
		}
		}		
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
	bool GUIManagerComp::GetIsValidInteractiveState(EUIInteractiveState NextInteractiveState)
	{
		switch (NextInteractiveState)
		{
		case EUIInteractiveState::Interactive:
		{
			if (InteractiveOverlayComp != nullptr)
			{
				return true;
			}
			else
			{
				return false;
			}
			break;
		}
		case ge::EUIInteractiveState::Passive:
		{
			if (PassiveOverlayComp != nullptr)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		}

		return false;
	}
}
