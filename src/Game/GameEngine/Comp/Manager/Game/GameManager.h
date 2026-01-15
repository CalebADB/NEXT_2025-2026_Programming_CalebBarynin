#ifndef _GGAMEMANAGERCOMP_H
#define _GGAMEMANAGERCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Manager/Manager.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Manager/Game/GameLevel.h"

namespace ge
{
	class GGameManagerComp : public GManagerComp
	{
	private:
		GGameData* GameData = nullptr;

		GUIManagerComp* UIManagerComp = nullptr;
		GRenderManagerComp* RenderManagerComp = nullptr;

		EGameInputType GameInputType = EGameInputType::Cursor;
		EUIInteractiveState UIInteractiveState = EUIInteractiveState::Interactive;
		math::MVector2 CursorPosition = math::MVector2::ZeroVector();
		math::MVector2 LastCursorPosition = math::MVector2::ZeroVector();
		math::MVector2 CursorDelta = math::MVector2::ZeroVector();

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

	private:
		void HandleGameInput(float deltaTime);
		void DetermineInputType();
		void HandleKeyboard();
		void HandleCursor(float deltaTime);
		void HandleController(float deltaTime);
		void HandleUI();

		void HandleLevel();
		void LoadLevel(EGameLevelType GameLevelTitle);
		void UnloadLevel();
		void CollectLevelData();
	};
};

#endif //_GGAMEMANAGERCOMP_H