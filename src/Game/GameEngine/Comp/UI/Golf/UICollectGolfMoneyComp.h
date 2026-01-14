#ifndef _GUICOLLECTGOLFMONEYCOMP_H
#define _GUICOLLECTGOLFMONEYCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"

#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class UICollectGolfMoneyComp : public GUIButtonComp
	{
	private:
		AWheatley* Wheatley = nullptr;
		float Money = 0.0f;

	public:
		UICollectGolfMoneyComp(const std::string& Name)
			:
			GUIButtonComp(Name)
		{
		}

		void Initialize(AWheatley* Wheatley, math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor);

	public:
		void SetMoney(float Money);
	protected:
		virtual void Trigger();
	};
};

#endif //_GUICOLLECTGOLFMONEYCOMP_H