#ifndef _GGAMELEVEL_H
#define _GGAMELEVEL_H

#include <map>

#include "GameEngine/Object.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"
#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"
#include "GameEngine/Actor/Trigger/GolfHole.h"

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
		GolfCourse1,
		GolfCourse2,
		GolfCourse3,
		GolfCourse4,
		GolfCourse5,
		GolfCourse6,
		DefenseForce1,
		DefenseForce2,
		DefenseForce3
	};

	class GGameLevel : public GObject
	{
	private:
		GGameData* GameGlobals = nullptr;

	protected:
		FDefenseForceRuleData DefenseForceRuleData;
		bool bIsDefenseForceLevel = false;
		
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

		virtual void Destroy();

	protected:
		void BuildDefaultPlayer();
		AWheatley* BuildWheatley(GGameData* GameData, AGolfHole* GolfHole);
		AMrBluey* BuildMrBluey(GGameData* GameData, math::MVector3 Position);
	public:
		APlayer* GetPlayer();
		std::map<EGameLevelType, GUILevelSelectButtonComp*> GetLevelSelectButtonCompMap() { return LevelSelectButtonCompMap; };
		bool GetIsDefenseForceLevel() { return bIsDefenseForceLevel; };
		bool GetShouldDisplayWinScreen();

	};

	class GDebug1GameLevel : public GGameLevel
	{
	private:

	public:
		GDebug1GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GDebug2GameLevel : public GGameLevel
	{
	private:

	public:
		GDebug2GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GDebug3GameLevel : public GGameLevel
	{
	private:

	public:
		GDebug3GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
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

	class GGolfCourse1GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse1GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GGolfCourse2GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse2GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GGolfCourse3GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse3GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GGolfCourse4GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse4GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GGolfCourse5GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse5GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

	class GGolfCourse6GameLevel : public GGameLevel
	{
	private:

	public:
		GGolfCourse6GameLevel(const std::string& Name)
			:
			GGameLevel(Name)
		{
		}

		virtual void Initialize(GGameData* GameData);
	};

};

#endif //_GGAMELEVEL_H