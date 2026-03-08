#include "GameManager.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Level/DefenseForceLevel/DefenseForceDebugLevel1.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceDebugLevel2.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceLevel1.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceLevel2.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceLevel3.h"

namespace ge
{
	void GGameManagerComp::Begin()
	{
		GManagerComp::Begin();

		GameData = GAMEWORLD->NewObject<GGameData>("GameGlobals");
	}

	void GGameManagerComp::Initialize(GUIManagerComp* UIManagerComp, GRenderManagerComp* RenderManagerComp)
	{
		this->UIManagerComp = UIManagerComp;
		this->RenderManagerComp = RenderManagerComp;

		LoadLevel(NextGameLevelType);
	}

	void GGameManagerComp::HandleGame(float deltaTime)
	{
		HandleGameInput(deltaTime);
		HandleLevel(deltaTime);
	}

	APlayer* GGameManagerComp::GetPlayer()
	{
		if (GameLevel == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "Error: GameLevel is nullptr");

			return nullptr;
		}

		return GameLevel->GetPlayer();
	}
	GGameData* GGameManagerComp::GetGameData()
	{
		return GameData;
	}

	void GGameManagerComp::HandleGameInput(float deltaTime)
	{
		HandleInputType();
		HandleCameraType();
		HandleUIType();
		HandleKeyboard();
		HandleUI();
	}

	void GGameManagerComp::HandleUIType()
	{
		switch (UIInteractiveState)
		{
		case EUIInteractiveState::Interactive:
		{
			if (!bShouldSwitchGameInputTypePressed && 
				(App::IsKeyPressed(App::KEY_V) || App::GetController().CheckButton(App::BTN_DPAD_DOWN)))
			{
				if (UIManagerComp->GetIsValidInteractiveState(EUIInteractiveState::Passive))
				{
					UIInteractiveState = EUIInteractiveState::Passive;
					UIManagerComp->SetInteractiveState(UIInteractiveState);
				}

				bShouldSwitchGameInputTypePressed = true;
			}
			else if (bShouldSwitchGameInputTypePressed && 
				!(App::IsKeyPressed(App::KEY_V) || App::GetController().CheckButton(App::BTN_DPAD_DOWN)))
			{
				bShouldSwitchGameInputTypePressed = false;
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (!bShouldSwitchGameInputTypePressed && 
				(App::IsKeyPressed(App::KEY_V) || App::GetController().CheckButton(App::BTN_DPAD_DOWN)))
			{
				if (UIManagerComp->GetIsValidInteractiveState(EUIInteractiveState::Interactive))
				{
					UIInteractiveState = EUIInteractiveState::Interactive;
					UIManagerComp->SetInteractiveState(UIInteractiveState);
				}
				
				bShouldSwitchGameInputTypePressed = true;
			}
			else if (bShouldSwitchGameInputTypePressed && 
				!(App::IsKeyPressed(App::KEY_V) || App::GetController().CheckButton(App::BTN_DPAD_DOWN)))
			{
				bShouldSwitchGameInputTypePressed = false;
			}
			break;
		}
		}
	}

	void GGameManagerComp::HandleInputType()
	{
		switch (GameInputType)
		{
		case EGameInputType::Cursor:
		{
			if (CheckActiveControllerInput())
			{
				GameInputType = EGameInputType::Controller;
				GetPlayer()->SetInputType(GameInputType);
			}

			break;
		}
		case EGameInputType::Controller:
		{
			if (CheckActiveCursorInput() || CheckActiveKeyboardInput())
			{
				GameInputType = EGameInputType::Cursor;
				GetPlayer()->SetInputType(GameInputType);
			}
			break;
		}
		}
	}

	void GGameManagerComp::HandleCameraType()
	{
		switch (GameCameraType)
		{
		case EGameCameraType::FirstPerson:
		{
			if (!bShouldSwitchGameCameraTypePressed && 
				(App::IsKeyPressed(App::KEY_X) || App::GetController().CheckButton(App::BTN_DPAD_RIGHT)))
			{
				GameCameraType = EGameCameraType::ThirdPerson;
				GetPlayer()->SetCameraType(GameCameraType);
				bShouldSwitchGameCameraTypePressed = true;
			}
			else if (bShouldSwitchGameCameraTypePressed && 
				!(App::IsKeyPressed(App::KEY_X) || App::GetController().CheckButton(App::BTN_DPAD_RIGHT)))
			{
				bShouldSwitchGameCameraTypePressed = false;
			}
			break;
		}
		case EGameCameraType::ThirdPerson:
		{
			if (!bShouldSwitchGameCameraTypePressed && 
				(App::IsKeyPressed(App::KEY_X) || App::GetController().CheckButton(App::BTN_DPAD_RIGHT)))
			{
				GameCameraType = EGameCameraType::FirstPerson;
				GetPlayer()->SetCameraType(GameCameraType);
				bShouldSwitchGameCameraTypePressed = true;
			}
			else if (bShouldSwitchGameCameraTypePressed && 
				!(App::IsKeyPressed(App::KEY_X) || App::GetController().CheckButton(App::BTN_DPAD_RIGHT)))
			{
				bShouldSwitchGameCameraTypePressed = false;
			}
			break;
		}
		}

	}

	void GGameManagerComp::HandleKeyboard()
	{
		if (App::IsKeyPressed(App::KEY_K) && App::IsKeyPressed(App::KEY_1))
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::Debug1;
		}
		else if (App::IsKeyPressed(App::KEY_K) && App::IsKeyPressed(App::KEY_2))
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::Debug2;
		}
		else if (App::IsKeyPressed(App::KEY_K) && App::IsKeyPressed(App::KEY_3)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::Debug3;
		}
		else if (App::IsKeyPressed(App::KEY_J) && App::IsKeyPressed(App::KEY_1)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::TitleMenu;
		}
		else if (App::IsKeyPressed(App::KEY_J) && App::IsKeyPressed(App::KEY_2)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::StoreMenu;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_1))
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::DefenseForceLevel1;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_2)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::DefenseForceLevel2;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_3)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::DefenseForceLevel3;
		}
	}

	void GGameManagerComp::HandleUI()
	{
		if (GameLevel == nullptr)
		{
			return;
		}

		for (std::pair<EGameLevelType, GUILevelSelectButtonComp*> LevelSelectButtonCompPair : GameLevel->GetLevelSelectButtonCompMap())
		{
			if (LevelSelectButtonCompPair.second == nullptr)
			{
				continue;
			}

			if (LevelSelectButtonCompPair.second->GetShouldChangeLevel())
			{
				bShouldSwitchLevels = true;
				NextGameLevelType = LevelSelectButtonCompPair.first;
			}
		}
	}

	bool GGameManagerComp::CheckActiveControllerInput()
	{
		if (App::GetController().CheckButton(App::BTN_LSTICK))
		{
			return true;
		}

		return false;
	}

	bool GGameManagerComp::CheckActiveCursorInput()
	{
		if (App::IsMousePressed(GLUT_LEFT_BUTTON))
		{
			return true;
		}
		
		return false;
	}

	bool GGameManagerComp::CheckActiveKeyboardInput()
	{
		if (App::IsKeyPressed(App::KEY_X))
		{
			return true;
		}

		return false;
	}

	void GGameManagerComp::HandleLevel(float deltaTime)
	{
		if (bShouldSwitchLevels)
		{
			UnloadLevel();
			LoadLevel(NextGameLevelType);

			bShouldSwitchLevels = false;
		}

		HandleLevelPhases(deltaTime);
	}

	void GGameManagerComp::LoadLevel(EGameLevelType GameLevelTitle)
	{
		switch (GameLevelTitle)
		{
		case EGameLevelType::Debug1:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceDebugLevel1>("DefenseForceDebugLevel1"); break;
		case EGameLevelType::Debug2:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceDebugLevel2>("DefenseForceDebugLevel2"); break;
		case EGameLevelType::Debug3:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceDebugLevel2>("DefenseForceDebugLevel2"); break;
		case EGameLevelType::TitleMenu:
			GameLevel = GAMEWORLD->NewObject<GTitleMenuGameLevel>("TitleMenuGameLevel"); break;
		case EGameLevelType::StoreMenu:
			GameLevel = GAMEWORLD->NewObject<GStoreMenuGameLevel>("StoreMenuGameLevel"); break;
		case EGameLevelType::DefenseForceLevel1:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceLevel1>("DefenseForceLevel1"); break;
		case EGameLevelType::DefenseForceLevel2:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceLevel2>("DefenseForceLevel2"); break;
		case EGameLevelType::DefenseForceLevel3:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceLevel3>("DefenseForceLevel3"); break;
		}

		GameLevel->Initialize(GameData);

		UIManagerComp->LoadOverlay(GameLevel->UIInteractiveOverlayComp, GameLevel->UIPassiveOverlayComp, (GameLevel->GetIsDefenseForceLevel() ? EUIInteractiveState::Passive : EUIInteractiveState::Interactive));

		if (GameLevel->GetIsDefenseForceLevel())
		{
			RenderManagerComp->AssignGameCamera(GameLevel->GetPlayer()->GetActiveCamera());
		}
	}

	void GGameManagerComp::UnloadLevel()
	{
		if (GameLevel == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "Warning: No level to unload");
			return;
		}

		CollectLevelData();

		GAMEWORLD->DestroyAttachedActors();

		RenderManagerComp->AssignGameCamera(nullptr);		

		GameLevel->Destroy();
		UIManagerComp->UnloadOverlay();

		GAMEWORLD->HandleGarbage();

		GameLevel = nullptr;
	}

	void GGameManagerComp::CollectLevelData()
	{
		if (GameLevel == nullptr)
		{
			debug::Output(debug::Always, "Error: GameLevel is null");
			return;
		}

		AMrBluey* MrBluey = (AMrBluey*)GameLevel->GetPlayer();

		if (MrBluey != nullptr)
		{
			GameData->MrBluey.Money = MrBluey->GetMoney();
			GameData->MrBluey.MaxFuelLevel = MrBluey->GetMaxFuelLevel();
			GameData->MrBluey.FuelLevel = MrBluey->GetFuelLevel();
			GameData->MrBluey.FuelTankVersion = MrBluey->GetFuelTankVersion();
		}

	}
	void GGameManagerComp::HandleLevelPhases(float deltaTime)
	{
		if (GameLevel == nullptr)
		{
			return;
		}

		GameLevel->HandlePhase(deltaTime);
	}
}
