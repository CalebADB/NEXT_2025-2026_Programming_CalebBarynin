#ifndef _GGAMEMANAGERCOMP_H
#define _GGAMEMANAGERCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Manager/Manager.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"
#include "GameEngine/Comp/Manager/Game/GameLevel.h"

namespace ge
{
	enum struct EGameInputType
	{
		Free,
		UI,
		PlayerCamera
	};

	class GGameManagerComp : public GManagerComp
	{
	private:
		GGameData* GameData = nullptr;

		GUIManagerComp* UIManagerComp = nullptr;
		GRenderManagerComp* RenderManagerComp = nullptr;
		GPhysicsManagerComp* PhysicsManagerComp = nullptr;

		EGameInputType GameInputType = EGameInputType::Free;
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
		void SetGameInputType(EGameInputType GameLevelType);
		void HandleKeyboard();
		void HandleCursor(float deltaTime);
		void HandleUI();
		void ReleaseCursor();
		void AttemptCaptureCursor();
		void ContainCursor();
		void CenterCursor();

		void HandleLevel();
		void LoadLevel(EGameLevelType GameLevelTitle);
		void UnloadLevel();
		void CollectLevelData();
	};
};

#endif //_GGAMEMANAGERCOMP_H