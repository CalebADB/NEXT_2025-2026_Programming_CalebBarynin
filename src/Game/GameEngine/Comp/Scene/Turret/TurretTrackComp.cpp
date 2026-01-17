#include "TurretTrackComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GTurretTrackComp::Initialize(GCameraComp* CameraComp, GPlanetNavigationComp* PlanetNavigationComp)
	{
		this->CameraComp = CameraComp;
		this->PlanetNavigationComp = PlanetNavigationComp;
	}

	void GTurretTrackComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		HandleIsOnValidLaunchPlanet();
		HandleGolfBall(deltaTime);
	}

	bool GTurretTrackComp::AttemptPickUpGolfBall(GPhysicalComp* PhysicalComp)
	{
		if(bIsHoldingGolfBall)
		{
			return false;
		}

		AGolfBall* GolfBall = (AGolfBall*)(PhysicalComp->GetActorRoot());

		if (GolfBall == nullptr)
		{
			return false;
		}

		LaunchPlanet = GolfBall->GetLastPlanet();

		GolfBall->Destroy();
		bIsHoldingGolfBall = true;

		return true;
	}

	void GTurretTrackComp::SetMaxThrowMagnitude(float MaxThrowMagnitude)
	{
		this->MaxThrowMagnitude = MaxThrowMagnitude;
	}

	void GTurretTrackComp::SetWindUpRate(float WindUpRate)
	{
		this->WindUpRate = WindUpRate;
	}

	void GTurretTrackComp::HandleIsOnValidLaunchPlanet()
	{
		if (LaunchPlanet == nullptr
			||
			PlanetNavigationComp->GetEmbarkedPlanetPhysicalComp()->GetActorRoot() == nullptr)
		{
			bIsOnValidLaunchPlanet = false;
		}
		else if (LaunchPlanet == PlanetNavigationComp->GetEmbarkedPlanetPhysicalComp()->GetActorRoot())
		{
			bIsOnValidLaunchPlanet = true;
		}

	}

	void GTurretTrackComp::HandleGolfBall(float deltaTime)
	{
		if (!bIsHoldingGolfBall)
		{
			return;
		}

		if (!bIsOnValidLaunchPlanet)
		{
			return;
		}

		if (App::IsMousePressed(GLUT_LEFT_BUTTON))
		{
			ThrowMagnitude += WindUpRate * deltaTime;
			ThrowMagnitude = fminf(ThrowMagnitude, MaxThrowMagnitude);
			ThrowMagnitude = fmaxf(ThrowMagnitude, MinThrowMagnitude);
			if (App::IsKeyPressed(App::KEY_ENTER))
			{
				Throw();
			}
		}
		else
		{
			ThrowMagnitude = 0;
		}
	}

	void GTurretTrackComp::Throw()
	{
		math::MQuaternion ForwardRotation = CameraComp->GetGlobalTransformData().Rotation;
		math::MVector3 ForwardDirection = math::MVector3::ForwardVector().GetRotatedBy(ForwardRotation);
		math::MVector3 SpawnDisplacement = ForwardDirection * 3;

		AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>("GolfBall", GAMEWORLD, GetGlobalTransformData().Position + SpawnDisplacement, math::MQuaternion::Identity());
		GolfBall->Initialize(ForwardDirection * ThrowMagnitude);
		GolfBall->SetLastPlanet(LaunchPlanet);
		LaunchPlanet = nullptr;

		ThrowCount++;
		ThrowMagnitude = 0.0f;
		bIsHoldingGolfBall = false;
	}

}

