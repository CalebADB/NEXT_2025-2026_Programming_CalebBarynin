#ifndef _GUICOMP_H
#define _GUICOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

namespace ge
{
	class GUIComp : public GComp
	{
	protected:
		math::MVector2 Position = math::MVector2(0.0f, 0.0f);

	public:
		GUIComp(const std::string& Name)
			:
			GComp(Name)
		{
		}

		void Initialize(math::MVector2 Position);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		virtual void SetPosition(math::MVector2 Position);
	};
};

#endif //_GUICOMP_H