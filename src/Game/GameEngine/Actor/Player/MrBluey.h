#ifndef _AMRBLUEY_H
#define _AMRBLUEY_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Player/Player.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Actor/Trigger/GolfHole.h"

namespace ge
{
	class AMrBluey : public APlayer
	{
	private:
		const float MrBlueyRadius = 1.0f;
		
		bool bIsGameWon = false;

		GGameData* GameData = nullptr;
		FDefenseForceRuleData DefenseForceRuleData = FDefenseForceRuleData();

		float LevelTime = 0.0f;

	public:
		AMrBluey(const std::string& Name)
			:
			APlayer(Name)
		{
		};

		void Initialize(GGameData* GameData, FDefenseForceRuleData DefenseForceRuleData, float Mass, math::MVector3 Velocity, math::MVector3 Color);

	public:
		float GetMoney() { return GameData->MrBluey.Money; };
		float GetMaxFuelLevel() { return GameData->MrBluey.MaxFuelLevel; };
		float GetFuelLevel() { return GameData->MrBluey.FuelLevel; };
		float GetFuelTankVersion() { return GameData->MrBluey.FuelTankVersion; };
		float GetFuelLevelRatio() { return GameData->MrBluey.FuelLevel / GameData->MrBluey.MaxFuelLevel; };

		bool GetIsHoldingGolfBall() { return PlayerArmComp->GetIsHoldingGolfBall(); };
		bool GetIsOnValidLaunchPlanet() { return PlayerArmComp->GetIsOnValidLaunchPlanet(); };
		int GetThrowCount() { return PlayerArmComp->GetThrowCount(); };
		float GetThrowMagnitude() { return PlayerArmComp->GetThrowMagnitude(); };
		float GetMaxThrowMagnitude() { return PlayerArmComp->GetMaxThrowMagnitude(); };
		
		float GetLevelTime() { return LevelTime; };
		bool GetIsGameWon() { return bIsGameWon; };

		int GetLevelReward() { return DefenseForceRuleData.LevelReward; };
		int GetPar() { return DefenseForceRuleData.Par; };
		int GetParBonus() { return DefenseForceRuleData.ParBonus; };
		int GetGoalTime() { return DefenseForceRuleData.GoalTime; };
		int GetTimeBonus() { return DefenseForceRuleData.TimeBonus; };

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

#endif //_AMRBLUEY_H