#include "UIWinScreenComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIWinScreenComp::Begin()
	{
		GUIComp::Begin();

		BackgroundComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundComp");
		AttachComp(this, BackgroundComp);

		WinTextComp = GAMEWORLD->NewComp<GUITextComp>("WinTextComp");
		AttachComp(this, WinTextComp);

		CalculationTextComp = GAMEWORLD->NewComp<GUITextComp>("CalculationTextComp");
		AttachComp(this, CalculationTextComp);

		CollectMoneyButtonComp = GAMEWORLD->NewComp<UICollectDefenseForceMoneyComp>("CollectMoneyButtonComp");
		AttachComp(this, CollectMoneyButtonComp);
	}

	void GUIWinScreenComp::Initialize(AMrBluey* MrBluey, GUICursorComp* CursorComp)
	{
		this->MrBluey = MrBluey;

		float BackgroundWidth = (APP_INIT_WINDOW_WIDTH) / 2.0f;
		float BackgroundHeight = (APP_INIT_WINDOW_HEIGHT) / 2.0f;
		float BackgroundX = BackgroundWidth / 2;
		float BackgroundY = BackgroundHeight / 2.0f;
		float FrameSpacing = 20.0f;

		BackgroundComp->Initialize(
			math::MVector2(BackgroundX, BackgroundY),
			math::MVector2(BackgroundWidth, BackgroundHeight),
			false, 9, math::MVector3::GetColorWinBackgroundBorder(), true, math::MVector3::GetColorWinBackground()
		);

		WinTextComp->Initialize(
			math::MVector2(BackgroundX + FrameSpacing, BackgroundY + (BackgroundHeight - FrameSpacing - 60)),
			math::MVector2(BackgroundWidth - (FrameSpacing * 2), 60),
			GLUT_BITMAP_HELVETICA_18, 20, 16, 3, // Text
			9, math::MVector3::GetColorWinBackgroundBorder(), true, math::MVector3::GetColorWinBackground()
		);

		CalculationTextComp->Initialize(
			math::MVector2(BackgroundX + FrameSpacing, BackgroundY + (BackgroundHeight - FrameSpacing - 60 - FrameSpacing - 160)),
			math::MVector2(BackgroundWidth - (FrameSpacing * 2), 160),
			GLUT_BITMAP_HELVETICA_12, 20, 16, 3, // Text
			9, math::MVector3::GetColorWinBackgroundBorder(), true, math::MVector3::GetColorWinBackground()
		);

		CollectMoneyButtonComp->Initialize(
			MrBluey,
			math::MVector2(BackgroundX + FrameSpacing, BackgroundY + FrameSpacing),
			math::MVector2(BackgroundWidth - (FrameSpacing * 2), 60),
			CursorComp,
			GLUT_BITMAP_HELVETICA_18, 20, 16, 3, // Text
			9, math::MVector3::GetColorWinBackgroundBorder(), true, math::MVector3::GetColorWinBackground()
		);

		WinTextComp->SetBaseText({
				{"YOU WON!"}
			});
		WinTextComp->SetParamText({
				{""}
			});

		CalculationTextComp->SetBaseText({
				{"Money Earned:"},
				{"Level Reward: "},
				{"Par Bonus   : Under Par: "," x "," Par Bonus: ", " = "},
				{"Time Bonus  : Under Time: "," x "," Time Bonus: ", " = "},
				{"Total       : "},
				{}
			});
		CollectMoneyButtonComp->SetBaseText({
				{"Collect: "}
			});
	}

	void GUIWinScreenComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		if (MrBluey->GetIsGameWon())
		{
			if (!bIsMoneyCalculated)
			{
				SetValues();
				bIsMoneyCalculated = true;
			}
		}
		else
		{
			return;
		}

		BackgroundComp->UpdateUI();
		WinTextComp->UpdateUI();
		CalculationTextComp->UpdateUI();
		CollectMoneyButtonComp->UpdateUI();

	}

	void GUIWinScreenComp::RenderUI()
	{
		GUIComp::RenderUI();

		if (!MrBluey->GetIsGameWon())
		{
			return;
		}
		BackgroundComp->RenderUI();
		WinTextComp->RenderUI();
		CalculationTextComp->RenderUI();
		CollectMoneyButtonComp->RenderUI();
	}

	void GUIWinScreenComp::SetValues()
	{
		float LevelReward = 0.0f;
		int UnderPar = 0;
		float ParBonus = 0.0f;
		float ParTotal = 0.0f;
		float UnderTime = 0.0f;
		float TimeBonus = 0.0f;
		float TimeTotal = 0.0f;
		Total = LevelReward + ParTotal + TimeTotal;
		
		CalculationTextComp->SetParamText({
				{""},
				{ToMoneyString(LevelReward)},
				{std::to_string(UnderPar), ToMoneyString(ParBonus), ToMoneyString(ParTotal)},
				{std::to_string((int)UnderTime), ToMoneyString(TimeBonus), ToMoneyString(TimeTotal)},
				{ToMoneyString(TimeTotal)},
				{}
			});

		CollectMoneyButtonComp->SetMoney(Total);
		CollectMoneyButtonComp->SetParamText({
				{ToMoneyString(Total)}
			});
	}
	std::string GUIWinScreenComp::ToMoneyString(float Money)
	{
		std::string MoneyCountString = std::to_string(Money);
		size_t DecimalPosition = MoneyCountString.find('.');

		return MoneyCountString.substr(0, DecimalPosition + 3);
	}
}

