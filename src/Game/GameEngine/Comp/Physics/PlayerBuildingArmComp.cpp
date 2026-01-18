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
	}

	void GPlayerBuildingArmComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		if (!DebugPressed &&
			App::IsKeyPressed(App::KEY_U))
		{
			DebugPressed = true;
			TakeTurretFrame(ETurretType::BlueyBlaster);
		}
		else if (DebugPressed &&
			!App::IsKeyPressed(App::KEY_U))
		{
			DebugPressed = false;
		}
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
			AttemptPlaceTurret();
			bShouldAttemptPlaceTurret = false;
			FrameMeshComp->SetIsVisible(false);
		}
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

	void GPlayerBuildingArmComp::AttemptPlaceTurret()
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
			return;
		}

		if (!NearestDefenseForcePlanet->AttemptPlaceTurret(TurretType, FramePosition))
		{
			debug::Output(debug::EOutputType::ToScreen, "AttemptPlaceTurret failed");
			return;
		}

		bIsHoldingTurretFrame = false;
		TurretType = ETurretType::Null;
	}
}

