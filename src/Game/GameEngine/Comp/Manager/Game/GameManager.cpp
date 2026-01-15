#include "GameManager.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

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

	void GGameManagerComp::HandleGameInput(float deltaTime)
	{
		DetermineInputType();
		HandleKeyboard();
		HandleCursor(deltaTime);
		HandleController(deltaTime);
		HandleUI();
	}

	void GGameManagerComp::DetermineInputType()
	{
		switch (GameInputType)
		{
		case EGameInputType::Cursor:
		{
			if (App::GetController().CheckButton(App::BTN_Y))
			{
				GameInputType = EGameInputType::Controller;
			}
			break;
		}
		case EGameInputType::Controller:
		{
			if (App::IsMousePressed(GLUT_LEFT_BUTTON))
			{
				GameInputType = EGameInputType::Cursor;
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

	void GGameManagerComp::HandleCursor(float deltaTime)
	{
		if (GameInputType != EGameInputType::Cursor)
		{
			return;
		}

		float MouseX = 0.0f;
		float MouseY = 0.0f;
		App::GetMousePos(MouseX, MouseY);
		CursorPosition = math::MVector2(MouseX, MouseY);
		CursorDelta = CursorPosition - LastCursorPosition;
		LastCursorPosition = CursorPosition;

		APlayer* Player = GetPlayer();
		if (Player != nullptr)
		{
			Player->FirstPersonCameraComp->RotateCameraPitchAndYawFromCursor(deltaTime, CursorDelta);
		}
	}

	void GGameManagerComp::HandleController(float deltaTime)
	{
		if (GameInputType != EGameInputType::Controller)
		{
			return;
		}

		APlayer* Player = GetPlayer();
		if (Player != nullptr)
		{
			CursorDelta = math::MVector2(App::GetController().GetRightThumbStickX(), App::GetController().GetRightThumbStickY());
			Player->FirstPersonCameraComp->RotateCameraPitchAndYawFromController(deltaTime, CursorDelta);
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
			GameLevel = GAMEWORLD->NewObject<GDebug1GameLevel>("Debug1GameLevel"); break;
		case EGameLevelType::Debug2:
			GameLevel = GAMEWORLD->NewObject<GDebug2GameLevel>("Debug2GameLevel"); break;			
		case EGameLevelType::Debug3:
			GameLevel = GAMEWORLD->NewObject<GDebug3GameLevel>("Debug3GameLevel"); break;
		case EGameLevelType::TitleMenu:
			GameLevel = GAMEWORLD->NewObject<GTitleMenuGameLevel>("TitleMenuGameLevel"); break;
		case EGameLevelType::StoreMenu:
			GameLevel = GAMEWORLD->NewObject<GStoreMenuGameLevel>("StoreMenuGameLevel"); break;
		case EGameLevelType::GolfCourse1:
			GameLevel = GAMEWORLD->NewObject<GGolfCourse1GameLevel>("GolfCourse1GameLevel"); break;
		case EGameLevelType::GolfCourse2:
			GameLevel = GAMEWORLD->NewObject<GGolfCourse2GameLevel>("GolfCourse2GameLevel"); break;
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
		UIManagerComp->LoadOverlay(GameLevel->UIInteractiveOverlayComp, GameLevel->UIPassiveOverlayComp);

		if (GameLevel->GetIsGolfLevel())
		{
			RenderManagerComp->AssignGameCamera(GameLevel->GetPlayer()->FirstPersonCameraComp);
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
