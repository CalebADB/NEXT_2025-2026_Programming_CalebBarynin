#ifndef _GUIGASSCALARBARCOMP_h
#define _GUIGASSCALARBARCOMP_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/UI/Elements/UIScalarBarComp.h"

#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Cursor/UICursorComp.h"


namespace ge
{
	class GUIFuelScalarBarComp : public GUIScalarBarComp
	{
	private:
		const int BarHeight = 20;
		const int TitleLength = 100;

		GUITextComp* FuelTitleTextComp = nullptr;

		AWheatley* Wheatley = nullptr;

		float FuelTankStorageBase = 0.0f;

		int BarLength = 0;
		int BarScale = 1.2f;


	public:
		GUIFuelScalarBarComp(const std::string& Name)
			:
			GUIScalarBarComp(Name)
		{
		};

		virtual void Begin();

		void Initialize(AWheatley* Wheatley);

		virtual void UpdateUI();
		virtual void RenderUI();

	public:
		void UpdateBarLength();
		virtual void SetSize(math::MVector2 Size);
	};
};

#endif //_UIGASSCALARBARCOMP_h