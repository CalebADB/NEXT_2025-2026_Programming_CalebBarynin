#include "PlayerInputComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GPlayerInputComp::Initialize(GCameraComp* CameraComp, GPhysicalComp* PhysicalComp, GPlanetNavigationComp* PlanetNavigationComp, AParticleEffect* ParticleEffect)
	{
		this->CameraComp = CameraComp;
		this->PhysicalComp = PhysicalComp;
		this->PlanetNavigationComp = PlanetNavigationComp;
		this->ParticleEffect = ParticleEffect;

		GAMEWORLD->PhysicsManagerComp->AddPlayerInputComp(this);
	}

	void GPlayerInputComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		UpdateFrameAcceleration();
	}

	void GPlayerInputComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemovePlayerInputComp(this);

		GComp::Destroy();
	}

	void GPlayerInputComp::SetInputType(EGameInputType GameInputType)
	{
		this->GameInputType = GameInputType;
	}

	void GPlayerInputComp::SetLocalUp(math::MVector3 LocalUp)
	{
		this->LocalUp = LocalUp;
	}

	void GPlayerInputComp::ApplyInputAcceleration()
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
			PlanetNavigationComp->AddSurfaceImpulse(FrameAcceleration);
			PlanetNavigationComp->SetLocalHorizontalFrameAcceleration(LocalHorizontalFrameAcceleration);
			break;
		}
		}
	}

	math::MVector3 GPlayerInputComp::GetJumpImpulseAcceleration()
	{
		bIsJumpQueued = false;

		return math::MVector3::UpVector().GetRotatedBy(GetGlobalTransformData().Rotation) * JumpImpulseFactor;
	}

	float GPlayerInputComp::GetFrameAcceleration()
	{
		return FrameAcceleration.GetMagnitude();
	}

	void GPlayerInputComp::SetIsSpaceForceApplied(bool bIsSpaceForceApplied)
	{
		this->bIsSpaceForceApplied = bIsSpaceForceApplied;
	}

	void GPlayerInputComp::SetSpaceForce(float SpaceForce)
	{
		this->SpaceForce = SpaceForce;
	}

	void GPlayerInputComp::SetJumpImpulseFactor(float JumpImpulseFactor)
	{
		this->JumpImpulseFactor = JumpImpulseFactor;
	}

	void GPlayerInputComp::SetSurfaceForce(float SurfaceForce)
	{
		this->SurfaceForce = SurfaceForce;
	}

	void GPlayerInputComp::UpdateFrameAcceleration()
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

		UpdateLocalHorizontalInput();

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
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration * SurfaceForce;

			break;
		}
		}

		//PhysicalComp->AddLinearImpulse(nullptr, FrameAcceleration);
	}

	void GPlayerInputComp::GetFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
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

	void GPlayerInputComp::GetSpaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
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

	void GPlayerInputComp::GetPlanetSurfaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation)
	{
		if (App::IsKeyPressed(App::KEY_SPACE)) // Space Key
		{
			bIsJumpQueued = true;
		}
	}

	void GPlayerInputComp::GetFrameAccelerationFromController(math::MQuaternion ForwardRotation)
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

	void GPlayerInputComp::GetSpaceFrameAccelerationFromController(math::MQuaternion ForwardRotation)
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

	void GPlayerInputComp::GetPlanetSurfaceFrameAccelerationFromController(math::MQuaternion ForwardRotation)
	{
		if (App::GetController().CheckButton(App::BTN_A))
		{
			bIsJumpQueued = true;
		}
	}
	void GPlayerInputComp::UpdateLocalHorizontalInput()
	{
		LocalHorizontalFrameAcceleration = math::MVector3::ZeroVector();

		switch (GameInputType)
		{
		case EGameInputType::Cursor:
		{
			GetLocalHorizontalInputFromCursor();
			break;
		}
		case EGameInputType::Controller:
		{
			GetLocalHorizontalInputFromController();
			break;
		}
		}
	}

	void GPlayerInputComp::GetLocalHorizontalInputFromCursor()
	{
		if (App::IsKeyPressed(App::KEY_A)) // A Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3::LeftVector();
		}
		if (App::IsKeyPressed(App::KEY_W)) // W Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3::BackwardVector();
		}
		if (App::IsKeyPressed(App::KEY_D)) // D Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3::RightVector();
		}
		if (App::IsKeyPressed(App::KEY_S)) // S Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3::ForwardVector();
		}
	}
	void GPlayerInputComp::GetLocalHorizontalInputFromController()
	{
		if (App::GetController().GetLeftThumbStickX() > ControllerStickDeadZone) // A Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3(App::GetController().GetLeftThumbStickX(), 0, 0);
		}
		if (App::GetController().GetLeftThumbStickY() > ControllerStickDeadZone) // W Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3(0, 0, -App::GetController().GetLeftThumbStickY());
		}
		if (App::GetController().GetLeftThumbStickX() < -ControllerStickDeadZone) // D Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3(App::GetController().GetLeftThumbStickX(), 0, 0);
		}
		if (App::GetController().GetLeftThumbStickY() < -ControllerStickDeadZone) // S Key
		{
			LocalHorizontalFrameAcceleration = LocalHorizontalFrameAcceleration - math::MVector3(0, 0, -App::GetController().GetLeftThumbStickY());
		}
	}
};
