#include "PlayerControllerComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GPlayerControllerComp::Initialize(GCameraComp* CameraComp, GPhysicalComp* PhysicalComp, GPlanetNavigationComp* PlanetNavigationComp, AParticleEffect* ParticleEffect)
	{
		this->CameraComp = CameraComp;
		this->PhysicalComp = PhysicalComp;
		this->PlanetNavigationComp = PlanetNavigationComp;
		this->ParticleEffect = ParticleEffect;

		GAMEWORLD->PhysicsManagerComp->AddPlayerControllerComp(this);
	}

	void GPlayerControllerComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		UpdateFrameAcceleration();
	}

	void GPlayerControllerComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemovePlayerControllerComp(this);

		GComp::Destroy();
	}

	void GPlayerControllerComp::SetInputType(EGameInputType GameInputType)
	{
		this->GameInputType = GameInputType;
	}

	void GPlayerControllerComp::SetLocalUp(math::MVector3 LocalUp)
	{
		this->LocalUp = LocalUp;
	}

	void GPlayerControllerComp::ApplyInputAcceleration()
	{
		switch (PhysicalComp->GetPhysicsType())
		{
		case EPhysicsType::Space:
		{
			ParticleEffect->DriveEffect(FrameAcceleration.GetMagnitude(), FrameAcceleration * -1);
			PhysicalComp->AddAcceleration(FrameAcceleration);
			break;
		}
		case EPhysicsType::PlanetSurface:
		{
			PlanetNavigationComp->AddTangentialAcceleration(FrameAcceleration);
			break;
		}
		}
	}

	math::MVector3 GPlayerControllerComp::GetJumpImpulseAcceleration()
	{
		bIsJumpQueued = false;

		return math::MVector3::UpVector().GetRotatedBy(GetGlobalTransformData().Rotation) * JumpImpulseFactor;
	}

	float GPlayerControllerComp::GetFrameAcceleration()
	{
		return FrameAcceleration.GetMagnitude();
	}

	void GPlayerControllerComp::SetIsSpaceForceApplied(bool bIsSpaceForceApplied)
	{
		this->bIsSpaceForceApplied = bIsSpaceForceApplied;
	}

	void GPlayerControllerComp::SetSpaceForce(float SpaceForce)
	{
		this->SpaceForce = SpaceForce;
	}

	void GPlayerControllerComp::SetJumpImpulseFactor(float JumpImpulseFactor)
	{
		this->JumpImpulseFactor = JumpImpulseFactor;
	}

	void GPlayerControllerComp::SetSurfaceForce(float SurfaceForce)
	{
		this->SurfaceForce = SurfaceForce;
	}


	void GPlayerControllerComp::UpdateFrameAcceleration()
	{
		FrameAcceleration = math::MVector3::ZeroVector();
		
		if (App::IsKeyPressed(App::KEY_F)) // F Key
		{
			PhysicalComp->StopMovement();
			return;
		}
		if (App::GetController().CheckButton(App::BTN_RSTICK)) // F Key
		{
			PhysicalComp->StopMovement();
			return;
		}

		math::MQuaternion ForwardRotation = CameraComp->GetGlobalTransformData().Rotation;


		switch (GameInputType)
		{
		case EGameInputType::Cursor:
		{
			GetFrameAccelerationFromCursor(ForwardRotation);

			switch (PhysicalComp->GetPhysicsType())
			{
			case EPhysicsType::Space:
			{
				GetSpaceFrameAccelerationFromCursor(ForwardRotation);

				break;
			}
			case EPhysicsType::PlanetSurface:
			{
				GetPlanetSurfaceFrameAccelerationFromCursor(ForwardRotation);

				break;
			}
			}

			break;
		}
		case ge::EGameInputType::Controller:
		{
			GetFrameAccelerationFromController(ForwardRotation);

			switch (PhysicalComp->GetPhysicsType())
			{
			case EPhysicsType::Space:
			{
				GetSpaceFrameAccelerationFromController(ForwardRotation);

				break;
			}
			case EPhysicsType::PlanetSurface:
			{
				GetPlanetSurfaceFrameAccelerationFromController(ForwardRotation);

				break;
			}
			}
		}
		}

		switch (PhysicalComp->GetPhysicsType())
		{
		case EPhysicsType::Space:
		{
			if (bIsSpaceForceApplied)
			{
				FrameAcceleration = FrameAcceleration * SpaceForce;
			}
			else
			{
				FrameAcceleration = math::MVector3::ZeroVector();
			}

			break;
		}
		case EPhysicsType::PlanetSurface:
		{
			FrameAcceleration = FrameAcceleration * SurfaceForce;

			break;
		}
		}

		//PhysicalComp->AddLinearImpulse(nullptr, FrameAcceleration);
	}

	void GPlayerControllerComp::GetFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
	{
		if (App::IsKeyPressed(App::KEY_A)) // A Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::LeftVector().GetRotatedBy(ForwardRotation);
		}
		if (App::IsKeyPressed(App::KEY_W)) // W Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::BackwardVector().GetRotatedBy(ForwardRotation);
		}
		if (App::IsKeyPressed(App::KEY_D)) // D Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::RightVector().GetRotatedBy(ForwardRotation);
		}
		if (App::IsKeyPressed(App::KEY_S)) // S Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::ForwardVector().GetRotatedBy(ForwardRotation);
		}
	}

	void GPlayerControllerComp::GetSpaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
	{
		if (App::IsKeyPressed(App::KEY_Q)) // Q Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::UpVector().GetRotatedBy(ForwardRotation);
		}
		if (App::IsKeyPressed(App::KEY_E)) // E Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3::DownVector().GetRotatedBy(ForwardRotation);
		}
	}

	void GPlayerControllerComp::GetPlanetSurfaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
	{
		if (App::IsKeyPressed(App::KEY_SPACE)) // Space Key
		{
			bIsJumpQueued = true;
		}
	}

	void GPlayerControllerComp::GetFrameAccelerationFromController(math::MQuaternion ForwardRotation)
	{
		if (App::GetController().GetLeftThumbStickX() > ControllerStickDeadZone) // A Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(App::GetController().GetLeftThumbStickX(), 0, 0).GetRotatedBy(ForwardRotation);
		}
		if (App::GetController().GetLeftThumbStickY() > ControllerStickDeadZone) // W Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(0, 0, -App::GetController().GetLeftThumbStickY()).GetRotatedBy(ForwardRotation);
		}
		if (App::GetController().GetLeftThumbStickX() < -ControllerStickDeadZone) // D Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(App::GetController().GetLeftThumbStickX(), 0, 0).GetRotatedBy(ForwardRotation);
		}
		if (App::GetController().GetLeftThumbStickY() < -ControllerStickDeadZone) // S Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(0, 0, -App::GetController().GetLeftThumbStickY()).GetRotatedBy(ForwardRotation);
		}
	}

	void GPlayerControllerComp::GetSpaceFrameAccelerationFromController(math::MQuaternion ForwardRotation)
	{
		if (App::GetController().GetLeftTrigger() > ControllerTriggerDeadZone) // Q Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(0, App::GetController().GetLeftTrigger(), 0).GetRotatedBy(ForwardRotation);
		}
		if (App::GetController().GetRightTrigger() > ControllerTriggerDeadZone) // E Key
		{
			FrameAcceleration = FrameAcceleration - math::MVector3(0, -App::GetController().GetRightTrigger(), 0).GetRotatedBy(ForwardRotation);
		}
	}

	void GPlayerControllerComp::GetPlanetSurfaceFrameAccelerationFromController(math::MQuaternion ForwardRotation)
	{
		if (App::GetController().CheckButton(App::BTN_A))
		{
			bIsJumpQueued = true;
		}
	}

};
