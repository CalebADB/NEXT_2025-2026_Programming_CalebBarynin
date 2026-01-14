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
		this->PhysicsManagerComp = PhysicsManagerComp;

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
			debug::Output(debug::EOutputType::Always, "Error: GameLevel_%s is nullptr");

			return nullptr;
		}

		return GameLevel->GetPlayer();
	}

	void GGameManagerComp::HandleGameInput(float deltaTime)
	{
		HandleKeyboard();
		HandleCursor(deltaTime);
		HandleUI();
	}

	void GGameManagerComp::SetGameInputType(EGameInputType GameInputType)
	{		
		this->GameInputType = GameInputType;

		switch (GameInputType)
		{
		case EGameInputType::Free:
		{
			ReleaseCursor();
			UIManagerComp->SetInteractiveState(EUIInteractiveState::Interactive_Paused);

			break;
		}
		case EGameInputType::UI:
		{
			ContainCursor();

			UIManagerComp->SetInteractiveState(EUIInteractiveState::Interactive);

			break;
		}
		case EGameInputType::PlayerCamera:
		{
			UIManagerComp->SetInteractiveState(EUIInteractiveState::Passive);

			break;
		}
		}
	}

	void GGameManagerComp::HandleKeyboard()
	{
		if (bIsSwitchLevelsPressed)
		{
			if (!App::IsKeyPressed(App::KEY_1))
			{
				bIsSwitchLevelsPressed = false;
				bShouldSwitchLevels = true;
			}
		}
		else
		{
			if (App::IsKeyPressed(App::KEY_1))
			{
				bIsSwitchLevelsPressed = true;
			}
		}

		if (App::IsKeyPressed(App::KEY_TAB) && App::IsKeyPressed(App::KEY_2))
		{
			SetGameInputType(EGameInputType::Free);
		}
		else if (App::IsKeyPressed(App::KEY_TAB) && App::IsKeyPressed(App::KEY_2))
		{
			switch (GameInputType)
			{
			case EGameInputType::UI:
			{
				if (GameLevel->GetIsGolfLevel())
				{
					SetGameInputType(EGameInputType::PlayerCamera);
				}				
				break;
			}
			case EGameInputType::PlayerCamera:
			{
				SetGameInputType(EGameInputType::UI);
				break;
			}
			}
		}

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
		ShowCursor(false);

		POINT MousePos;
		if (GetCursorPos(&MousePos))
		{
			CursorPosition = math::MVector2(
				static_cast<float>(MousePos.x),
				static_cast<float>(MousePos.y)
			);

			CursorDelta = CursorPosition - LastCursorPosition;
		}

		switch (GameInputType)
		{
		case EGameInputType::Free:
		{
			AttemptCaptureCursor();

			break;
		}
		case EGameInputType::UI:
		{
			break;
		}
		case EGameInputType::PlayerCamera:
		{
			APlayer* Player = GetPlayer();
			if (Player != nullptr)
			{
				Player->FirstPersonCameraComp->RotateCameraPitchAndYawFromCursor(deltaTime, CursorDelta);
			}

			CenterCursor();

			break;
		}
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

			if (GameLevel->GetShouldDisplayWinScreen())
			{
				SetGameInputType(EGameInputType::UI);
			}
		}
	}

	void GGameManagerComp::ReleaseCursor()
	{
		ClipCursor(NULL);
	}

	void GGameManagerComp::AttemptCaptureCursor()
	{
		if (0 < CursorPosition.X && CursorPosition.X < APP_INIT_WINDOW_WIDTH
			&&
			0 < CursorPosition.Y && CursorPosition.Y < APP_INIT_WINDOW_HEIGHT)
		{
			if (App::IsMousePressed(GLUT_LEFT_BUTTON) || App::IsMousePressed(GLUT_RIGHT_BUTTON))
			{
				SetGameInputType(EGameInputType::UI);
			}
		}
	}

	void GGameManagerComp::ContainCursor()
	{
		HWND hwnd = GetForegroundWindow();
		RECT rect;
		GetClientRect(hwnd, &rect);
		POINT topLeft = { rect.left, rect.top };
		POINT bottomRight = { rect.right, rect.bottom };
		ClientToScreen(hwnd, &topLeft);
		ClientToScreen(hwnd, &bottomRight);
		rect.left = topLeft.x;
		rect.top = topLeft.y;
		rect.right = bottomRight.x;
		rect.bottom = bottomRight.y;
		ClipCursor(&rect);
	}

	void GGameManagerComp::CenterCursor()
	{
		int centerX = APP_INIT_WINDOW_WIDTH / 2;
		int centerY = APP_INIT_WINDOW_HEIGHT / 2;
		SetCursorPos(centerX, centerY);
		LastCursorPosition = math::MVector2(centerX, centerY);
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

		SetGameInputType(EGameInputType::UI);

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
