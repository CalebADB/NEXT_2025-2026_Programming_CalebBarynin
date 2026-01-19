#include "PlayerTurretArmComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GPlayerTurretArmComp::Begin()
	{
		GComp::Begin();

		TurretMuzzleComp = GAMEWORLD->NewComp<GTurretMuzzleComp>(std::string("TurretMuzzleComp"));
		AttachComp(this, TurretMuzzleComp);
	}


	void GPlayerTurretArmComp::Initialize(GCameraComp* CameraComp)
	{
		this->CameraComp = CameraComp;

		TurretMuzzleComp->Initialize(EBulletType::BlueyBlaster, 0.7f, 20.0f, math::MVector3::ForwardVector());
		ThirdPersonMuzzleRotationDisplacement = math::MQuaternion::RotationFromVectorToVector(math::MVector3::ForwardVector(), math::MVector3(0.0f, 0.2f, 2.0f)).GetNormalized();
	}

	void GPlayerTurretArmComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		HandleTurretMuzzle(deltaTime);
	}


	void GPlayerTurretArmComp::SetIsOnTrack(bool bIsOnTrack)
	{
		this->bIsOnTrack = bIsOnTrack;
	}

	void GPlayerTurretArmComp::HandleTurretMuzzle(float deltaTime)
	{
		HandleInput();

		TurretMuzzleComp->SetShouldFire(bIsFireTurret);
		HandleMuzzlePosition();
	}


	void GPlayerTurretArmComp::HandleInput()
	{
		if (App::GetController().CheckButton(App::BTN_B))
		{
			bIsFireTurret = !bIsFireTurret;
		}
	}

	void GPlayerTurretArmComp::HandleMuzzlePosition()
	{
		if (bIsOnTrack)
		{
			math::MTransformData TransformData = math::MTransformData::Identity();
			TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(MuzzleDirection, math::MVector3::UpVector()).GetNormalized();
			TransformData.Position = (MuzzleDirection * MuzzleDistance).GetRotatedBy(TransformData.Rotation);

			TurretMuzzleComp->SetLocalTransformData(TransformData);
		}
		else
		{
			math::MTransformData TransformData = math::MTransformData::Identity();
			TransformData.Rotation = CameraComp->GetCameraOrientation();
			switch (CameraComp->GetCameraType())
			{
			case EGameCameraType::FirstPerson: TransformData.Position = (MuzzleDirection * MuzzleDistance).GetRotatedBy(TransformData.Rotation); break;
			case EGameCameraType::ThirdPerson: TransformData.Position = (MuzzleDirection * MuzzleDistance).GetRotatedBy(TransformData.Rotation).GetRotatedBy(ThirdPersonMuzzleRotationDisplacement); break;
			}

			TurretMuzzleComp->SetLocalTransformData(TransformData);
		}
	}
}


