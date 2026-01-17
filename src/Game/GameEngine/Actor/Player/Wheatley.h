#ifndef _AWHEATLEY_H
#define _AWHEATLEY_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Player/Player.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Trigger/GolfHole.h"

namespace ge
{
	struct FGolfRuleData
	{
		float LevelReward = 50.0f;
		int Par = 1;
		float ParBonus = 50.0f;
		float GoalTime = 60.0f;
		float TimeBonus = 1.0f;
	};

	class AWheatley : public APlayer
	{
	private:
		const float Radius = 1.0f;
		
		bool bIsGameWon = false;

		GGameData* GameData = nullptr;
		FGolfRuleData GolfRuleData = FGolfRuleData();
		AGolfHole* GolfHole = nullptr;

		float LevelTime = 0.0f;

	public:
		AWheatley(const std::string& Name)
			:
			APlayer(Name)
		{
		};

		void Initialize(GGameData* GameData, FGolfRuleData GolfRuleData, AGolfHole* GolfHole, float Mass, math::MVector3 Velocity, math::MVector3 Color);

	public:
		float GetMoney() { return GameData->Wheatley.Money; };
		float GetMaxFuelLevel() { return GameData->Wheatley.MaxFuelLevel; };
		float GetFuelLevel() { return GameData->Wheatley.FuelLevel; };
		float GetFuelTankVersion() { return GameData->Wheatley.FuelTankVersion; };
		float GetFuelLevelRatio() { return GameData->Wheatley.FuelLevel / GameData->Wheatley.MaxFuelLevel; };

		bool GetIsHoldingGolfBall() { return PlayerArmComp->GetIsHoldingGolfBall(); };
		bool GetIsOnValidLaunchPlanet() { return PlayerArmComp->GetIsOnValidLaunchPlanet(); };
		int GetThrowCount() { return PlayerArmComp->GetThrowCount(); };
		float GetThrowMagnitude() { return PlayerArmComp->GetThrowMagnitude(); };
		float GetMaxThrowMagnitude() { return PlayerArmComp->GetMaxThrowMagnitude(); };
		
		float GetLevelTime() { return LevelTime; };
		bool GetIsGameWon() { return bIsGameWon; };

		int GetLevelReward() { return GolfRuleData.LevelReward; };
		int GetPar() { return GolfRuleData.Par; };
		int GetParBonus() { return GolfRuleData.ParBonus; };
		int GetGoalTime() { return GolfRuleData.GoalTime; };
		int GetTimeBonus() { return GolfRuleData.TimeBonus; };

		void SpendMoney(float Money);
		void ReceiveMoney(float Money);
		void SetMaxFuelLevel(float MaxFuelLevel);
		void SetFuelLevel(float FuelLevel);
		void SetFuelTankVersion(int FuelTankVersion);
		void SetJetpackThrust(float JetpackThrust);
		void SetSpaceBootsImpulse(float JetpackThrust);
		void SetSpaceBootsSpeed(float SurfaceThrust);

		void UpgradeFuelTank(float Price, int NewVersion, float NewMaxFuelLevel);
		void UpgradeFuelTankCPU(float Price, int NewVersion, float NewWindUpRate);
		void UpgradeJetpack(float Price, int NewVersion, float NewJetpackThrust);
		void UpgradeSpaceBoots(float Price, int NewVersion, float NewJumpImpulse);
		void UpgradeArmServos(float Price, int NewVersion, float NewMaxThrowImpulse);
		void UpgradeArmServosCPU(float Price, int NewVersion, float NewWindUpRate);

	protected:
		virtual void Update(float deltaTime);

	private:
		void HandleFuel(float deltaTime);
	};
};

#endif //_AWHEATLEY_H