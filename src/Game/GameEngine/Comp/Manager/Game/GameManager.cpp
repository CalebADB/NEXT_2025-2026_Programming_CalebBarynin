#include "GameManager.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Level/DefenseForceLevel/DefenseForceDebugLevel1.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceDebugLevel2.h"
#include "GameEngine/Level/DefenseForceLevel/DefenseForceLevel1.h"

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
		HandleLevel();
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
			if (!bShouldSwitchGameInputTypePressed && App::IsKeyPressed(App::KEY_V))
			{
				if (UIManagerComp->GetIsValidInteractiveState(EUIInteractiveState::Passive))
				{
					UIInteractiveState = EUIInteractiveState::Passive;
					UIManagerComp->SetInteractiveState(UIInteractiveState);
				}

				bShouldSwitchGameInputTypePressed = true;
			}
			else if (bShouldSwitchGameInputTypePressed && !App::IsKeyPressed(App::KEY_V))
			{
				bShouldSwitchGameInputTypePressed = false;
			}
			break;
		}
		case EUIInteractiveState::Passive:
		{
			if (!bShouldSwitchGameInputTypePressed && App::IsKeyPressed(App::KEY_V))
			{
				if (UIManagerComp->GetIsValidInteractiveState(EUIInteractiveState::Interactive))
				{
					UIInteractiveState = EUIInteractiveState::Interactive;
					UIManagerComp->SetInteractiveState(UIInteractiveState);
				}
				
				bShouldSwitchGameInputTypePressed = true;
			}
			else if (bShouldSwitchGameInputTypePressed && !App::IsKeyPressed(App::KEY_V))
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
			if (!bShouldSwitchGameCameraTypePressed && App::IsKeyPressed(App::KEY_X))
			{
				GameCameraType = EGameCameraType::ThirdPerson;
				GetPlayer()->SetCameraType(GameCameraType);
				bShouldSwitchGameCameraTypePressed = true;
			}
			else if (bShouldSwitchGameCameraTypePressed && !App::IsKeyPressed(App::KEY_X))
			{
				bShouldSwitchGameCameraTypePressed = false;
			}
			break;
		}
		case EGameCameraType::ThirdPerson:
		{
			if (!bShouldSwitchGameCameraTypePressed && App::IsKeyPressed(App::KEY_X))
			{
				GameCameraType = EGameCameraType::FirstPerson;
				GetPlayer()->SetCameraType(GameCameraType);
				bShouldSwitchGameCameraTypePressed = true;
			}
			else if (bShouldSwitchGameCameraTypePressed && !App::IsKeyPressed(App::KEY_X))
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
			NextGameLevelType = EGameLevelType::GolfCourse1;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_2)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::GolfCourse2;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_3)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::GolfCourse3;
		}
		else if (App::IsKeyPressed(App::KEY_L) && App::IsKeyPressed(App::KEY_4)) 
		{
			bShouldSwitchLevels = true;
			NextGameLevelType = EGameLevelType::GolfCourse4;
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

	void GGameManagerComp::HandleLevel()
	{
		if (bShouldSwitchLevels)
		{
			UnloadLevel();
			LoadLevel(NextGameLevelType);

			bShouldSwitchLevels = false;
		}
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
			GameLevel = GAMEWORLD->NewObject<GDebug3GameLevel>("Debug3GameLevel"); break;
		case EGameLevelType::TitleMenu:
			GameLevel = GAMEWORLD->NewObject<GTitleMenuGameLevel>("TitleMenuGameLevel"); break;
		case EGameLevelType::StoreMenu:
			GameLevel = GAMEWORLD->NewObject<GStoreMenuGameLevel>("StoreMenuGameLevel"); break;
		case EGameLevelType::GolfCourse1:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceDebugLevel1>("DefenseForceDebugLevel1"); break;
		case EGameLevelType::GolfCourse2:
			GameLevel = GAMEWORLD->NewObject<GDefenseForceDebugLevel2>("DefenseForceDebugLevel2"); break;
		case EGameLevelType::GolfCourse3:
			GameLevel = GAMEWORLD->NewObject<GGolfCourse3GameLevel>("GolfCourse3GameLevel"); break;
		case EGameLevelType::GolfCourse4:
			return; // GameLevel = GAMEWORLD->NewObject<GGolfCourse4GameLevel>("GolfCourse4GameLevel"); break;
		case EGameLevelType::GolfCourse5:
			return; // GameLevel = GAMEWORLD->NewObject<GGolfCourse5GameLevel>("GolfCourse5GameLevel"); break;
		case EGameLevelType::GolfCourse6:
			return; // GameLevel = GAMEWORLD->NewObject<GGolfCourse6GameLevel>("GolfCourse6GameLevel"); break;
		}

		GameLevel->Initialize(GameData);

		UIManagerComp->LoadOverlay(GameLevel->UIInteractiveOverlayComp, GameLevel->UIPassiveOverlayComp, (GameLevel->GetIsGolfLevel() ? EUIInteractiveState::Passive : EUIInteractiveState::Interactive));

		if (GameLevel->GetIsGolfLevel())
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

		AWheatley* Wheatley = (AWheatley*)GameLevel->GetPlayer();

		if (Wheatley != nullptr)
		{
			GameData->Wheatley.Money = Wheatley->GetMoney();
			GameData->Wheatley.MaxFuelLevel = Wheatley->GetMaxFuelLevel();
			GameData->Wheatley.FuelLevel = Wheatley->GetFuelLevel();
			GameData->Wheatley.FuelTankVersion = Wheatley->GetFuelTankVersion();
		}

	}
}
