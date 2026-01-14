#include "PlayerControllerComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"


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

	math::MVector3 GPlayerControllerComp::GetJumpImpulse()
	{
		bIsJumpQueued = false;

		return LocalUp * JumpImpulseFactor;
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


	void GPlayerControllerComp::UpdateFrameAcceleration()
	{
		FrameAcceleration = math::MVector3::ZeroVector();
		
		if (App::IsKeyPressed(App::KEY_F)) // F Key
		{
			PhysicalComp->StopMovement();
			return;
		}


		math::MQuaternion ForwardRotation = CameraComp->GetGlobalTransformData().Rotation;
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

		switch (PhysicalComp->GetPhysicsType())
		{
		case EPhysicsType::Space:
		{
			if (App::IsKeyPressed(App::KEY_Q)) // Q Key
			{
				FrameAcceleration = FrameAcceleration - math::MVector3::UpVector().GetRotatedBy(ForwardRotation);
			}
			if (App::IsKeyPressed(App::KEY_E)) // E Key
			{
				FrameAcceleration = FrameAcceleration - math::MVector3::DownVector().GetRotatedBy(ForwardRotation);
			}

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
			if (App::IsKeyPressed(App::KEY_SPACE)) // Space Key
			{
				bIsJumpQueued = true;
			}

			FrameAcceleration = FrameAcceleration * SurfaceForce;
			break;
		}
		}

		//PhysicalComp->AddLinearImpulse(nullptr, FrameAcceleration);
	}
};
