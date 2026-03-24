#include "MrBluey.h"

namespace ge
{
	void AMrBluey::Initialize(GGameData* GameData, FDefenseForceRuleData DefenseForceRuleData, float Mass, math::MVector3 Velocity, math::MVector3 Color)
	{
		this->DefenseForceRuleData = DefenseForceRuleData;
		this->GameData = GameData;

		APlayer::Initialize("Mr Bluey", Mass, Velocity, MrBlueyRadius, math::MVector3::GetColorMrBluey());

		SetJetpackThrust(GameData->MrBluey.JetpackThrust);
		SetSpaceBootsImpulse(GameData->MrBluey.JumpImpulse);
		SetSpaceBootsSpeed(GameData->MrBluey.SurfaceThrust);

		PhysicalComp->SetBaseHealth(19001.0f);
		PhysicalComp->SetHealth(19001.0f);
		PhysicalComp->SetDamage(100.0f);
		PhysicalComp->SetReward(0);

		PhysicalComp->SetCollisionMask(ECollisionMask::Bluey);
	}

	void AMrBluey::SpendMoney(float Money)
	{
		GameData->MrBluey.Money -= Money;
	}

	void AMrBluey::ReceiveMoney(float Money)
	{
		GameData->MrBluey.Money += Money;
	}

	void AMrBluey::SetMaxFuelLevel(float MaxFuelLevel)
	{
		GameData->MrBluey.MaxFuelLevel = MaxFuelLevel;
	}

	void AMrBluey::SetFuelLevel(float FuelLevel)
	{
		GameData->MrBluey.FuelLevel = FuelLevel;
	}

	void AMrBluey::SetFuelTankVersion(int FuelTankVersion)
	{
		GameData->MrBluey.FuelTankVersion = FuelTankVersion;
	}

	void AMrBluey::SetJetpackThrust(float JetpackThrust)
	{
		APlayer::InputComp->SetSpaceForce(JetpackThrust);
	}
	void AMrBluey::SetSpaceBootsImpulse(float JetpackThrust)
	{
		APlayer::InputComp->SetJumpImpulseFactor(JetpackThrust);
	}
	void AMrBluey::SetSpaceBootsSpeed(float SurfaceThrust)
	{
		APlayer::InputComp->SetSurfaceForce(SurfaceThrust);
	}
	void AMrBluey::UpgradeFuelTank(float Price, int NewVersion, float NewMaxFuelLevel)
	{
		SpendMoney(Price);
		GameData->MrBluey.FuelTankVersion = NewVersion;
		GameData->MrBluey.MaxFuelLevel = NewMaxFuelLevel;
	}

	void AMrBluey::UpgradeFuelTankCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->MrBluey.FuelTankCPUVersion = NewVersion;
		GameData->MrBluey.FuelEfficiency = NewWindUpRate;

	}

	void AMrBluey::UpgradeJetpack(float Price, int NewVersion, float NewJetpackThrust)
	{
		SpendMoney(Price);
		GameData->MrBluey.JetpackVersion = NewVersion;
		GameData->MrBluey.JetpackThrust = NewJetpackThrust;

		SetJetpackThrust(NewJetpackThrust);
	}

	void AMrBluey::UpgradeSpaceBoots(float Price, int NewVersion, float NewJumpImpulse)
	{
		SpendMoney(Price);
		GameData->MrBluey.SpaceBootsVersion = NewVersion;
		GameData->MrBluey.JumpImpulse = NewJumpImpulse;

		SetSpaceBootsImpulse(NewJumpImpulse);

	}

	void AMrBluey::UpgradeArmServos(float Price, int NewVersion, float NewMaxThrowImpulse)
	{
		SpendMoney(Price);
		GameData->MrBluey.ArmServosVersion = NewVersion;
		GameData->MrBluey.MaxThrowImpulse = NewMaxThrowImpulse;
	}

	void AMrBluey::UpgradeArmServosCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->MrBluey.ArmServosCPUVersion = NewVersion;
		GameData->MrBluey.WindUpRate = NewWindUpRate;
	}

	bool AMrBluey::AttemptPurchaseTurret(ETurretType TurretType)
	{
		if (PlayerBuildingArmComp->GetIsHoldingTurretFrame()) return false;

		float TurretCost = 0.0f;
		switch (TurretType)
		{
		case ETurretType::BlueyBlaster:
		{
			TurretCost = GameData->BlueyBlasterTurretEntityData.Cost;
			break;
		}
		}
		

		if (TurretCost > GameData->MrBluey.Money) return false;

		SpendMoney(TurretCost);
		return true;
	}

	void AMrBluey::Update(float deltaTime)
	{
		APlayer::Update(deltaTime);

		LevelTime += deltaTime;

		if (false)
		{
			bIsGameWon = true;
		}

		if (false)
		{
			HandleFuel(deltaTime);
		}
	}
	void AMrBluey::HandleFuel(float deltaTime)
	{
		if (PhysicalComp->GetPhysicsType() != EPhysicsType::Space)
		{
			return;
		}

		if (GameData->MrBluey.FuelLevel <= 0.0f)
		{
			InputComp->SetIsSpaceForceApplied(false);
			return;
		}

		float JetpackFrameAcceleration = InputComp->GetFrameAcceleration();
		float FuelVolumeUsed = (JetpackFrameAcceleration / GameData->MrBluey.FuelEfficiency) * deltaTime;
		GameData->MrBluey.FuelLevel -= FuelVolumeUsed;
	}
}
