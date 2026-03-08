#ifndef _GGAMEMANAGERCOMP_H
#define _GGAMEMANAGERCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Manager/Manager.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Input/PlayerInputComp.h"
#include "GameEngine/Level/GameLevel.h"

namespace ge
{
	class GGameManagerComp : public GManagerComp
	{
	private:
		GGameData* GameData = nullptr;

		GUIManagerComp* UIManagerComp = nullptr;
		GRenderManagerComp* RenderManagerComp = nullptr;

		EGameInputType GameInputType = EGameInputType::Cursor;
		bool bShouldSwitchGameInputTypePressed = false;
		EGameCameraType GameCameraType = EGameCameraType::ThirdPerson;
		bool bShouldSwitchGameCameraTypePressed = false;
		EUIInteractiveState UIInteractiveState = EUIInteractiveState::Interactive;
		bool bShouldSwitchUIInteractiveStatePressed = false;
		

		bool bIsSwitchLevelsPressed = false;
		bool bShouldSwitchLevels = false;
		EGameLevelType NextGameLevelType = EGameLevelType::TitleMenu;

		GGameLevel* GameLevel = nullptr;

	public:
		GGameManagerComp(const std::string& Name)
			:
			GManagerComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(GUIManagerComp* UIManagerComp, GRenderManagerComp* RenderManagerComp);

		void HandleGame(float deltaTime);

	public:
		APlayer* GetPlayer();

		GGameData* GetGameData();

	private:
		void HandleGameInput(float deltaTime);
		void HandleInputType();
		void HandleCameraType();
		void HandleUIType();
		void HandleKeyboard();
		void HandleUI();
		bool CheckActiveControllerInput();
		bool CheckActiveCursorInput();
		bool CheckActiveKeyboardInput();


		void HandleLevel(float deltaTime);
		void LoadLevel(EGameLevelType GameLevelTitle);
		void UnloadLevel();
		void CollectLevelData();
		void HandleLevelPhases(float deltaTime);
	};
};

#endif //_GGAMEMANAGERCOMP_H