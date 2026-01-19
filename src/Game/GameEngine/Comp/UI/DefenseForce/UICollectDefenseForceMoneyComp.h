#ifndef _GUICOLLECTDEFENSEFORCEMONEYCOMP_H
#define _GUICOLLECTDEFENSEFORCEMONEYCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"

#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class UICollectDefenseForceMoneyComp : public GUIButtonComp
	{
	private:
		AMrBluey* MrBluey = nullptr;
		float Money = 0.0f;

	public:
		UICollectDefenseForceMoneyComp(const std::string& Name)
			:
			GUIButtonComp(Name)
		{
		}

		void Initialize(AMrBluey* MrBluey, math::MVector2 Position, math::MVector2 Size, GUICursorComp* CursorComp, void* Font, int TextBorderSpacing, int TextHeight, int TextSpacing, int BorderThickness, math::MVector3 BorderColor, bool bIsFilled, math::MVector3 FillColor);

	public:
		void SetMoney(float Money);
	protected:
		virtual void Trigger();
	};
};

#endif //_GUICOLLECTDEFENSEFORCEMONEYCOMP_H