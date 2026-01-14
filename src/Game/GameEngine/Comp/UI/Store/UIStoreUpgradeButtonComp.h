#ifndef _GUISTOREUPGRADEBUTTONCOMP_H
#define _GUISTOREUPGRADEBUTTONCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Store/UIStoreButtonComp.h"

#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"

namespace ge
{
	class GUIStoreUpgradeButtonComp : public GUIStoreButtonComp
	{
	private:
		std::string ItemTitle;
		std::string ItemFunction;
		float ItemBaseCapacity = 0.0f;
		int UpgradeMaxVersion = 1;
		float UpgradePriceRate = 0.0f;
		float UpgradePriceBase = 0.0f;
		float UpgradeImprovementRate = 0.0f;

	protected:
		int ItemVersion = 1;
		float ItemCapacity = 0.0f;
		float NewItemPrice = 0.0f;
		float NewItemCapacity = 0.0f;

		math::MVector2 GridOrigin = math::MVector2(20.0f, 120.0f);
		math::MVector2 Size = math::MVector2(300.0f, 95.0f);
		float Spacing = 20.0f;

	public:
		GUIStoreUpgradeButtonComp(const std::string& Name)
			:
			GUIStoreButtonComp(Name)
		{
		}

		void Initialize(
			math::MVector2 GridPosition, GUICursorComp* CursorComp,
			std::string ItemTitle, std::string ItemFunction,
			float ItemBaseCapacity, 
			int UpgradeMaxVersion,
			float UpgradePriceRate,
			float UpgradePriceBase,
			float UpgradeImprovementRate);

		virtual void UpdateUI();

	public:
		void SetValues(int ItemVersion, float ItemCapacity);
	};
};

#endif //_GUISTOREUPGRADEBUTTONCOMP_H