#ifndef _GUICURSORCOMP_H
#define _GUICURSORCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/UIComp.h"

namespace ge
{
	class GUICursorComp : public GUIComp
	{
	private:
		math::MVector2 Position = math::MVector2::ZeroVector();
		math::MVector3 Color = math::MVector3(1.0f, 0, 0);
	public:
		GUICursorComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		}

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		math::MVector2 GetCursorPosition();

	private:
		void DrawCursor();

	};
};

#endif //_GUICURSORCOMP_H