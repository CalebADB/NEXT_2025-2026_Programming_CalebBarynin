#include "PlayerBuildingArmComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GPlayerBuildingArmComp::Begin()
	{
		GComp::Begin();

		FrameMeshComp = GAMEWORLD->NewComp<GCubeMeshComp>(std::string("CubeMeshComp"));
		AttachComp(this, FrameMeshComp);
	}


	void GPlayerBuildingArmComp::Initialize(GCameraComp* CameraComp)
	{
		this->CameraComp = CameraComp;

		FrameMeshComp->Initialize(FrameSize, StandbyColor, false);
		FrameMeshComp->SetIsVisible(false);
		FrameMeshComp->SetIsWireframe(true);
		math::MTransformData TransformData = math::MTransformData::Identity();
		TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::UpVector(), math::MVector3::OneVector()).GetNormalized();
		FrameMeshComp->SetLocalTransformData(TransformData);
	}

	void GPlayerBuildingArmComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		HandleBuilding(deltaTime);
	}

	void GPlayerBuildingArmComp::TakeTurretFrame(ETurretType TurretType)
	{
		this->TurretType = TurretType;
		bIsHoldingTurretFrame = true;

		FrameMeshComp->SetIsVisible(true);
		FrameMeshComp->SetColor(StandbyColor);
	}

	void GPlayerBuildingArmComp::UnlockDefenseForcePlanet(ADefenseForcePlanet* DefenseForcePlanet)
	{
		if (DefenseForcePlanet == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "DefenseForcePlanet is nullptr");

			return;
		}

		UnlockedDefenseForcePlanets.push_back(DefenseForcePlanet);		
	}

	void GPlayerBuildingArmComp::HandleBuilding(float deltaTime)
	{
		HandleFrame();

		HandleInput();
		
		if (bShouldAttemptPlaceTurret)
		{
			if (AttemptPlaceTurret())
			{
				FrameMeshComp->SetIsVisible(false);
			}
			else
			{
				FrameMeshComp->SetColor(BadPlacementColor);
				bIsBadPlacementColor = true;
				BadPlacementColorTimeRemaining = BadPlacementColorPeriod;
			}
			bShouldAttemptPlaceTurret = false;
		}

		HandleBadPlacement(deltaTime);
	}

	void GPlayerBuildingArmComp::HandleInput()
	{
		if (bIsHoldingTurretFrame &&
			!bIsPlaceTurretPressed && 
			App::GetController().CheckButton(App::BTN_X))
		{
			bIsPlaceTurretPressed = true;
			bShouldAttemptPlaceTurret = true;
		}
		else if (bIsPlaceTurretPressed && 
			!App::GetController().CheckButton(App::BTN_X))
		{
			bIsPlaceTurretPressed = false;
		}
	}

	void GPlayerBuildingArmComp::HandleFrame()
	{		
		math::MTransformData TransformData = math::MTransformData::Identity();
		TransformData.Rotation = CameraComp->GetCameraOrientation();
		switch (CameraComp->GetCameraType())
		{
		case EGameCameraType::FirstPerson: TransformData.Position = FirstPersonFrameHoldingDisplacement.GetRotatedBy(TransformData.Rotation); break;
		case EGameCameraType::ThirdPerson: TransformData.Position = ThirdPersonFrameHoldingDisplacement.GetRotatedBy(TransformData.Rotation); break;
		}
		
		FrameMeshComp->SetLocalTransformData(TransformData);


	}

	void GPlayerBuildingArmComp::HandleBadPlacement(float deltaTime)
	{
		if (!bIsBadPlacementColor) return;

		BadPlacementColorTimeRemaining -= deltaTime;
		
		if (BadPlacementColorTimeRemaining <= 0.01f)
		{
			FrameMeshComp->SetColor(StandbyColor);
			bIsBadPlacementColor = false;
		}
	}

	bool GPlayerBuildingArmComp::AttemptPlaceTurret()
	{
		ADefenseForcePlanet* NearestDefenseForcePlanet = nullptr;
		float NearestDefenseForcePlanetDistance = MinFrameToDefenseForcePlanetDistance;
		math::MVector3 FramePosition = FrameMeshComp->GetGlobalTransformData().Position;

		for (ADefenseForcePlanet* DefenseForcePlanet : UnlockedDefenseForcePlanets)
		{

			float DefenseForcePlanetDistance = (FramePosition - DefenseForcePlanet->GetGlobalTransformData().Position).GetMagnitude();
			if (DefenseForcePlanetDistance < NearestDefenseForcePlanetDistance)
			{
				NearestDefenseForcePlanet = DefenseForcePlanet;
				NearestDefenseForcePlanetDistance = NearestDefenseForcePlanetDistance;
			}
		}

		if (NearestDefenseForcePlanet == nullptr)
		{
			debug::Output(debug::EOutputType::ToScreen, "NearestDefenseForcePlanet is nullptr");
			return false;
		}

		if (!NearestDefenseForcePlanet->AttemptPlaceTurret(TurretType, FramePosition))
		{
			debug::Output(debug::EOutputType::ToScreen, "AttemptPlaceTurret failed");
			return false;
		}

		bIsHoldingTurretFrame = false;
		TurretType = ETurretType::Null;

		return true;
	}
}

