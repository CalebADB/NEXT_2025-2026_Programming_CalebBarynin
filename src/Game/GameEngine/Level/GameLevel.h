#ifndef _GGAMELEVEL_H
#define _GGAMELEVEL_H

#include <map>

#include "GameEngine/Object.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

namespace ge
{		
	enum struct EGameLevelType
	{
		Default,

		Debug1,
		Debug2,
		Debug3,

		TitleMenu,
		StoreMenu,
		DefenseForceLevel1,
		DefenseForceLevel2,
		DefenseForceLevel3,
		DefenseForce1,
		DefenseForce2,
		DefenseForce3
	};

	class GGameLevel : public GObject
	{
	private:
		GGameData* GameGlobals = nullptr;

	protected:
		bool bIsDefenseForceLevel = false;
		FDefenseForceRuleData DefenseForceRuleData;
		std::vector<FDefenseForceWaveData> DefenseForceWaveDatas;
		int WaveIdx = 0;
		EDefenseForceWaveStepType DefenseForceWaveStepType = EDefenseForceWaveStepType::Null;
		float WaveStepTime = 0.0f;

		bool bIsDefenseForceLevelFinished = false;
		APlayer* Player = nullptr;

		std::map<EGameLevelType, GUILevelSelectButtonComp*> LevelSelectButtonCompMap;

	public:
		GUIOverlayComp* UIInteractiveOverlayComp = nullptr;
		GUIOverlayComp* UIPassiveOverlayComp = nullptr;

	public:
		GGameLevel(const std::string& Name)
			:
			GObject(Name)
		{
		}

		virtual void Begin();

		virtual void Initialize(GGameData* GameData);

	public:
		virtual void Destroy();

	protected:
		void BuildDefaultPlayer();
		AMrBluey* BuildMrBluey(GGameData* GameData, math::MVector3 Position);

	public:
		APlayer* GetPlayer();
		std::map<EGameLevelType, GUILevelSelectButtonComp*> GetLevelSelectButtonCompMap() { return LevelSelectButtonCompMap; };
		bool GetIsDefenseForceLevel() { return bIsDefenseForceLevel; };
		bool GetShouldDisplayWinScreen();

		void HandleWave(float deltaTime);

	protected:
		virtual void InitializeWaveData();
		virtual void BuildWave();
	};


	class GTitleMenuGameLevel : public GGameLevel
	{
	private:

	public:
		GTitleMenuGameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GStoreMenuGameLevel : public GGameLevel
	{
	private:

	public:
		GStoreMenuGameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};
};

#endif //_GGAMELEVEL_H