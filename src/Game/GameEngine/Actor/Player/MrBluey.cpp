#include "MrBluey.h"

namespace ge
{
	void AMrBluey::Initialize(GGameData* GameData, FGolfRuleData GolfRuleData, AGolfHole* GolfHole, float Mass, math::MVector3 Velocity, math::MVector3 Color)
	{
		this->GolfRuleData = GolfRuleData;
		this->GolfHole = GolfHole;
		this->GameData = GameData;

		APlayer::Initialize(Mass, Velocity, Radius, Color);

		SetJetpackThrust(GameData->Wheatley.JetpackThrust);
		SetSpaceBootsImpulse(GameData->Wheatley.JumpImpulse);
		SetSpaceBootsSpeed(GameData->Wheatley.SurfaceThrust);

		PlayerArmComp->SetMaxThrowMagnitude(GameData->Wheatley.MaxThrowImpulse);
		PlayerArmComp->SetWindUpRate(GameData->Wheatley.WindUpRate);
	}

	void AMrBluey::SpendMoney(float Money)
	{
		GameData->Wheatley.Money -= Money;
	}

	void AMrBluey::ReceiveMoney(float Money)
	{
		GameData->Wheatley.Money += Money;
	}

	void AMrBluey::SetMaxFuelLevel(float MaxFuelLevel)
	{
		GameData->Wheatley.MaxFuelLevel = MaxFuelLevel;
	}

	void AMrBluey::SetFuelLevel(float FuelLevel)
	{
		GameData->Wheatley.FuelLevel = FuelLevel;
	}

	void AMrBluey::SetFuelTankVersion(int FuelTankVersion)
	{
		GameData->Wheatley.FuelTankVersion = FuelTankVersion;
	}

	void AMrBluey::SetJetpackThrust(float JetpackThrust)
	{
		APlayer::ControllerComp->SetSpaceForce(JetpackThrust);
	}
	void AMrBluey::SetSpaceBootsImpulse(float JetpackThrust)
	{
		APlayer::ControllerComp->SetJumpImpulseFactor(JetpackThrust);
	}
	void AMrBluey::SetSpaceBootsSpeed(float SurfaceThrust)
	{
		APlayer::ControllerComp->SetSurfaceForce(SurfaceThrust);
	}
	void AMrBluey::UpgradeFuelTank(float Price, int NewVersion, float NewMaxFuelLevel)
	{
		SpendMoney(Price);
		GameData->Wheatley.FuelTankVersion = NewVersion;
		GameData->Wheatley.MaxFuelLevel = NewMaxFuelLevel;
	}

	void AMrBluey::UpgradeFuelTankCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->Wheatley.FuelTankCPUVersion = NewVersion;
		GameData->Wheatley.FuelEfficiency = NewWindUpRate;

	}

	void AMrBluey::UpgradeJetpack(float Price, int NewVersion, float NewJetpackThrust)
	{
		SpendMoney(Price);
		GameData->Wheatley.JetpackVersion = NewVersion;
		GameData->Wheatley.JetpackThrust = NewJetpackThrust;

		SetJetpackThrust(NewJetpackThrust);
	}

	void AMrBluey::UpgradeSpaceBoots(float Price, int NewVersion, float NewJumpImpulse)
	{
		SpendMoney(Price);
		GameData->Wheatley.SpaceBootsVersion = NewVersion;
		GameData->Wheatley.JumpImpulse = NewJumpImpulse;

		SetSpaceBootsImpulse(NewJumpImpulse);

	}

	void AMrBluey::UpgradeArmServos(float Price, int NewVersion, float NewMaxThrowImpulse)
	{
		SpendMoney(Price);
		GameData->Wheatley.ArmServosVersion = NewVersion;
		GameData->Wheatley.MaxThrowImpulse = NewMaxThrowImpulse;

		PlayerArmComp->SetMaxThrowMagnitude(NewMaxThrowImpulse);
	}

	void AMrBluey::UpgradeArmServosCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->Wheatley.ArmServosCPUVersion = NewVersion;
		GameData->Wheatley.WindUpRate = NewWindUpRate;

		PlayerArmComp->SetWindUpRate(NewWindUpRate);
	}

	void AMrBluey::Update(float deltaTime)
	{
		APlayer::Update(deltaTime);

		LevelTime += deltaTime;

		if (GolfHole != nullptr
			&&
			GolfHole->GetIsBallHoled())
		{
			bIsGameWon = true;
		}

		if (GolfHole != nullptr)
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

		if (GameData->Wheatley.FuelLevel <= 0.0f)
		{
			ControllerComp->SetIsSpaceForceApplied(false);
			return;
		}

		float JetpackFrameAcceleration = ControllerComp->GetFrameAcceleration();
		float FuelVolumeUsed = (JetpackFrameAcceleration / GameData->Wheatley.FuelEfficiency) * deltaTime;
		GameData->Wheatley.FuelLevel -= FuelVolumeUsed;
	}
}
