#ifndef _GGAMEDATA_H
#define _GGAMEDATA_H

#include "GameEngine/Object.h"
#include "GameEngine/Actor/Actor.h"

namespace ge
{
	enum struct EGameInputType
	{
		Cursor,
		Controller
	};

	enum struct EGameCameraType
	{
		FirstPerson,
		ThirdPerson
	};

	class FGameEntityData
	{
	public:
		float Health = 0.0f;
		float Damage = 0.0f;
		int Cost = 0.0f;
		int Reward = 0.0f;

		FGameEntityData::FGameEntityData() {};

		FGameEntityData::FGameEntityData(
			float Health,
			float Damage,
			int Cost,
			int Reward)
			:
			Health(Health),
			Damage(Damage),
			Cost(Cost),
			Reward(Reward)
		{
		}
	};

	enum struct EDefenseForcePhaseEndType
	{
		Timed,
		MrPinkyTargetsDestroyed,
		TutorialStepsCompleted
	};

	enum struct EDefenseForcePhaseStepType
	{
		Null,
		Preceeding,
		Active,
		Proceeding
	};

	struct FDefenseForcePhaseData
	{
		std::vector<EDefenseForcePhaseEndType> PhaseEndTypes;

		int Reward = 0;

		std::vector<std::string> PreceedingBaseText = { "" };
		std::vector<std::string> ActiveBaseText = { "" };
		std::vector<std::string> ProceedingBaseText = { "" };

		float PreceedingTime = 0.0f;
		float ProceedingTime = 0.0f;

		float AllottedTime = 0.0f;

		int NumMrPinkyTargetActors = 0;
		int NumRemainingMrPinkyTargetActors = 0;

		std::vector<AActor*> MrBlueyTutorialActors;
		int NumMrBlueyTutorialActors = 0;
		int NumRemainingMrBlueyTutorialActors = 0;
	};

	struct FDefenseForceRuleData
	{
		int LevelReward = 0;
		int Par = 0; 
		int ParBonus = 0; 
		int GoalTime = 0; 
		int TimeBonus = 0; 
	};


	class GGameData : public GObject
	{
	public:
		// Mr Bluey Team
		FGameEntityData MrBlueyEntityData = FGameEntityData(
			20000.0f,
			200.0f,
			0,
			0);

		FGameEntityData BlueyBlasterTurretEntityData = FGameEntityData(
			10000.0f,
			1000.0f,
			600,
			0);

		FGameEntityData BlueyShotgunTurretEntityData = FGameEntityData(
			1000.0f,
			1000.0f,
			600,
			0);

		FGameEntityData BlueyBlasterBulletEntityData = FGameEntityData(
			100.0f,
			150.0f,
			0,
			0);

		// Dr Pinky Team
		FGameEntityData PinkyBlasterTurretEntityData = FGameEntityData(
			500.0f,
			500.0f,
			200,
			2500);

		FGameEntityData PinkyShotgunTurretEntityData = FGameEntityData(
			500.0f,
			500.0f,
			200,
			2500);

		FGameEntityData PinkyBlasterBulletEntityData = FGameEntityData(
			50.0f,
			60.0f,
			0,
			5);

		// Planets
		FGameEntityData PurpleDefenseForcePlanetEntityData = FGameEntityData(
			5000.0f,
			5000.0f,
			0,
			0);

		FGameEntityData BrownDefenseForcePlanetEntityData = FGameEntityData(
			5000.0f,
			5000.0f,
			0,
			0);


	public:
		const float DefenseForceLevel1Reward = 500.0f;
		const float DefenseForceLevel2Reward = 2000.0f;
		const float DefenseForceLevel3Reward = 6000.0f;

		const float FuelPrice = 0.7;

		const float FuelTankStorageBase = 100.0f;
		const int FuelTankUpgradeMaxVersion = 5;
		const float FuelTankUpgradePriceRate = 1.3f;
		const float FuelTankUpgradePriceBase = 300.0f;
		const float FuelTankUpgradeImprovementRate = 0.4f;

		const float FuelTankCPUEfficiencyBase = 10.0f;
		const int FuelTankCPUUpgradeMaxVersion = 10;
		const float FuelTankCPUUpgradePriceRate = 1.1f;
		const float FuelTankCPUUpgradePriceBase = 400.0f;
		const float FuelTankCPUUpgradeImprovementRate = 0.2f;

		const float JetpackThrustBase = 10.0f;
		const int JetpackUpgradeMaxVersion = 4;
		const float JetpackUpgradePriceRate = 2.0f;
		const float JetpackUpgradePriceBase = 600.0f;
		const float JetpackUpgradeImprovementRate = 3.8f;

		const float SpaceBootsThrustBase = 4.0f;
		const int SpaceBootsUpgradeMaxVersion = 5;
		const float SpaceBootsUpgradePriceRate = 1.3f;
		const float SpaceBootsUpgradePriceBase = 500.0f;
		const float SpaceBootsUpgradeImprovementRate = 0.4f;

		const float ArmServosThrustBase = 40.0f;
		const int ArmServosUpgradeMaxVersion = 5;
		const float ArmServosUpgradePriceRate = 1.9f;
		const float ArmServosUpgradePriceBase = 100.0f;
		const float ArmServosUpgradeImprovementRate = 0.4f;

		const float ArmServosCPUEfficiencyBase = 5.0f;
		const int ArmServosCPUUpgradeMaxVersion = 5;
		const float ArmServosCPUUpgradePriceRate = 1.3f;
		const float ArmServosCPUUpgradePriceBase = 100.0f;
		const float ArmServosCPUUpgradeImprovementRate = 0.4f;

		struct FMrBlueyData
		{
			float Money = 10000.0f;

			int DefenseForceLevelsUnlocked = 3;

			int FuelTankVersion = 1;
			int FuelTankCPUVersion = 1;
			int JetpackVersion = 1;
			int SpaceBootsVersion = 1;
			int ArmServosVersion = 1;
			int ArmServosCPUVersion = 1;

			float MaxFuelLevel = 0.0f;
			float FuelLevel = 0.0f;
			float FuelEfficiency = 0.0f;

			float JetpackThrust = 0.0f;

			float JumpImpulse = 0.0f;
			float SurfaceThrust = 0.0f;

			float MaxThrowImpulse = 0.0f;
			float WindUpRate = 0.0f;

			FMrBlueyData::FMrBlueyData(
				float MaxFuelLevel,
				float FuelLevel,
				float FuelEfficiency,
				float JetpackThrust,
				float JumpImpulse,
				float SurfaceThrust,
				float MaxThrowImpulse,
				float WindUpRate)
			{
				this->MaxFuelLevel = MaxFuelLevel;
				this->FuelLevel = FuelLevel;
				this->FuelEfficiency = FuelEfficiency;
				this->JetpackThrust = JetpackThrust;
				this->JumpImpulse = JumpImpulse;
				this->SurfaceThrust = SurfaceThrust;
				this->MaxThrowImpulse = MaxThrowImpulse;
				this->WindUpRate = WindUpRate;
			}

			FMrBlueyData::FMrBlueyData()
			{

			}

		};
		FMrBlueyData MrBluey = FMrBlueyData(
			FuelTankStorageBase,
			FuelTankStorageBase * 0.8f,
			FuelTankCPUEfficiencyBase,
			JetpackThrustBase,
			SpaceBootsThrustBase,
			20.0f,
			ArmServosThrustBase,
			ArmServosCPUEfficiencyBase
		);
		GGameData(const std::string& Name)
			:
			GObject(Name)
		{

		}

		// TODO: Save and Load features
	};
}

#endif //_GGAMEDATA_H