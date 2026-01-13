#include "UIComp.h"

namespace ge
{
	void GUIComp::Initialize(math::MVector2 Position)
	{
		this->Position = Position;
	}
	void GUIComp::UpdateUI()
	{
	}
	void GUIComp::RenderUI()
	{

	}
	void GUIComp::SetPosition(math::MVector2 Position)
	{
		this->Position = Position;
	}
}

