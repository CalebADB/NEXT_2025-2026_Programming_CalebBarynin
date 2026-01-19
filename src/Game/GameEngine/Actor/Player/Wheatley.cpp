#include "Wheatley.h"

namespace ge
{
	void AWheatley::Initialize(GGameData* GameData, FGolfRuleData GolfRuleData, AGolfHole* GolfHole, float Mass, math::MVector3 Velocity, math::MVector3 Color)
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

		PhysicalComp->SetCollisionMask(ECollisionMask::Bluey);
	}

	void AWheatley::SpendMoney(float Money)
	{
		GameData->Wheatley.Money -= Money;
	}

	void AWheatley::ReceiveMoney(float Money)
	{
		GameData->Wheatley.Money += Money;
	}

	void AWheatley::SetMaxFuelLevel(float MaxFuelLevel)
	{
		GameData->Wheatley.MaxFuelLevel = MaxFuelLevel;
	}

	void AWheatley::SetFuelLevel(float FuelLevel)
	{
		GameData->Wheatley.FuelLevel = FuelLevel;
	}

	void AWheatley::SetFuelTankVersion(int FuelTankVersion)
	{
		GameData->Wheatley.FuelTankVersion = FuelTankVersion;
	}

	void AWheatley::SetJetpackThrust(float JetpackThrust)
	{
		APlayer::InputComp->SetSpaceForce(JetpackThrust);
	}
	void AWheatley::SetSpaceBootsImpulse(float JetpackThrust)
	{
		APlayer::InputComp->SetJumpImpulseFactor(JetpackThrust);
	}
	void AWheatley::SetSpaceBootsSpeed(float SurfaceThrust)
	{
		APlayer::InputComp->SetSurfaceForce(SurfaceThrust);
	}
	void AWheatley::UpgradeFuelTank(float Price, int NewVersion, float NewMaxFuelLevel)
	{
		SpendMoney(Price);
		GameData->Wheatley.FuelTankVersion = NewVersion;
		GameData->Wheatley.MaxFuelLevel = NewMaxFuelLevel;
	}

	void AWheatley::UpgradeFuelTankCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->Wheatley.FuelTankCPUVersion = NewVersion;
		GameData->Wheatley.FuelEfficiency = NewWindUpRate;

	}

	void AWheatley::UpgradeJetpack(float Price, int NewVersion, float NewJetpackThrust)
	{
		SpendMoney(Price);
		GameData->Wheatley.JetpackVersion = NewVersion;
		GameData->Wheatley.JetpackThrust = NewJetpackThrust;

		SetJetpackThrust(NewJetpackThrust);
	}

	void AWheatley::UpgradeSpaceBoots(float Price, int NewVersion, float NewJumpImpulse)
	{
		SpendMoney(Price);
		GameData->Wheatley.SpaceBootsVersion = NewVersion;
		GameData->Wheatley.JumpImpulse = NewJumpImpulse;

		SetSpaceBootsImpulse(NewJumpImpulse);

	}

	void AWheatley::UpgradeArmServos(float Price, int NewVersion, float NewMaxThrowImpulse)
	{
		SpendMoney(Price);
		GameData->Wheatley.ArmServosVersion = NewVersion;
		GameData->Wheatley.MaxThrowImpulse = NewMaxThrowImpulse;

		PlayerArmComp->SetMaxThrowMagnitude(NewMaxThrowImpulse);
	}

	void AWheatley::UpgradeArmServosCPU(float Price, int NewVersion, float NewWindUpRate)
	{
		SpendMoney(Price);
		GameData->Wheatley.ArmServosCPUVersion = NewVersion;
		GameData->Wheatley.WindUpRate = NewWindUpRate;

		PlayerArmComp->SetWindUpRate(NewWindUpRate);
	}

	void AWheatley::Update(float deltaTime)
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
	void AWheatley::HandleFuel(float deltaTime)
	{
		if (PhysicalComp->GetPhysicsType() != EPhysicsType::Space)
		{
			return;
		}

		if (GameData->Wheatley.FuelLevel <= 0.0f)
		{
			InputComp->SetIsSpaceForceApplied(false);
			return;
		}

		float JetpackFrameAcceleration = InputComp->GetFrameAcceleration();
		float FuelVolumeUsed = (JetpackFrameAcceleration / GameData->Wheatley.FuelEfficiency) * deltaTime;
		GameData->Wheatley.FuelLevel -= FuelVolumeUsed;
	}
}
