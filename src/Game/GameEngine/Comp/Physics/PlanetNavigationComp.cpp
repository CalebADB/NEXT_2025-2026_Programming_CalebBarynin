#include "PlanetNavigationComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Planet/Planet.h"
#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

namespace ge
{
	void GPlanetNavigationComp::Initialize(GPhysicalComp* PhysicalComp, float GroundDisplacement)
	{
		this->PhysicalComp = PhysicalComp;
		this->GroundDisplacement = GroundDisplacement;

		GAMEWORLD->PhysicsManagerComp->AddPlanetNavigationComp(this);
	}
	void GPlanetNavigationComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		if (!IsEmbarked())
		{
			return;
		}

		ApplyTangentialAcceleration(deltaTime);

		if (NavigatorTangentialSpeed < 0.1f)
		{
			return;
		}
		math::MVector3 EulerDirection = math::MQuaternion::ToEuler(Direction).GetNormalized();
		if (!math::MVector3::IsValid(EulerDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: EulerDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			EulerDirection = math::MVector3::ZeroVector();
		}

		SphericalLocation = math::MQuaternion::FromEuler(EulerDirection * (deltaTime * NavigatorTangentialSpeed/ 360) * math::M_PI) * SphericalLocation;
		if (!math::MVector3::IsValid(math::MQuaternion::ToEuler(SphericalLocation)))
		{
			debug::Output(debug::EOutputType::Always, "Error: SphericalLocation for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}
		PhysicalComp->SetPlanetSurfaceVelocity(NavigatorTangentialFrameAcceleration);

		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();
	}
	void GPlanetNavigationComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemovePlanetNavigationComp(this);

		GComp::Destroy();
	}
	void GPlanetNavigationComp::EmbarkOn(APlanet* Planet, math::MVector3 NavigatorVelocity)
	{		
		debug::Output(debug::EOutputType::ToScreenFrameLife_B, "Actor_%s EmbarkOn Planet_%s", this->GetActorRoot()->GetCharName(), Planet->GetCharName());
		if (PhysicalComp->CheckOngoingCollision(Planet->GetPhysicalComp()))
		{
			debug::Output(debug::EOutputType::ToScreenFrameLife_B, "Actor_%s is still colliding with Planet_%s", this->GetActorRoot()->GetCharName(), Planet->GetCharName());
			return;
		}
		
		math::MVector3 EmbarkerToPlanetGlobal = Planet->GetGlobalTransformData().Position - this->GetGlobalTransformData().Position;

		math::MVector3 CameraForward = math::MVector3::RightVector().GetRotatedBy(GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->GetCameraOrientation());
		
		if (math::MVector3::IsZeroVector(NavigatorVelocity))
		{
			NavigatorVelocity = EmbarkerToPlanetGlobal.GetRotatedBy(math::MQuaternion::FromEuler(math::MVector3(0.1f, 0.1f, 0.1f)).GetNormalized()) * 0.1f;
		}

		float DotProduct = math::MVector3::CalcDotProduct(NavigatorVelocity, EmbarkerToPlanetGlobal);
		math::MVector3 NavigatorVelocityDirection = NavigatorVelocity.GetNormalized();
		if (!math::MVector3::IsValid(NavigatorVelocityDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: GPlanetNavigationComp_%s created invalid NavigatorVelocityDirection", this->GetCharName());
			NavigatorVelocityDirection = math::MVector3::ZeroVector();
		}

		//debug::Output(debug::EOutputType::ToScreen, "LANDING BEGIN\n\n\n%20s 1 DotProduct: %.2f", this->GetCharName(), DotProduct);
		//debug::Output(debug::EOutputType::ToScreen, "%20s 1 EmbarkerToPlanetGlobal: (%.2f, %.2f, %.2f)", this->GetCharName(), EmbarkerToPlanetGlobal.X, EmbarkerToPlanetGlobal.Y, EmbarkerToPlanetGlobal.Z);
		//debug::Output(debug::EOutputType::ToScreen, "%20s 1 NavigatorVelocity: (%.2f, %.2f, %.2f)", this->GetCharName(), NavigatorVelocity.X, NavigatorVelocity.Y, NavigatorVelocity.Z);
		if ((EmbarkerToPlanetGlobal + (NavigatorVelocityDirection * 0.01f)).GetMagnitude() < EmbarkerToPlanetGlobal.GetMagnitude())
		{
			debug::Output(debug::EOutputType::Physics, "%s 1 Exiting the planet\n\n\nLANDING Canceled", this->GetActorRoot()->GetCharName());

			return;
		}


		ASpherePlanet* SpherePlanet = (ASpherePlanet*)Planet;
		if (SpherePlanet == nullptr)
		{
			return;
		}
		debug::Output(debug::EOutputType::Physics, "\n\n\nLANDING END");

		EmbarkedPlanet = Planet;
		AActor* Navigator = (AActor*)GetActorRoot();
		Planet->AttachActor(Navigator);
		
		PhysicalComp->SetPhysicsType(EPhysicsType::PlanetSurface);

		math::MTransformData NavigatorTransformData = Navigator->GetGlobalTransformData();
		math::MTransformData PlanetTransformData = Planet->GetGlobalTransformData();
		math::MVector3 NavigatorUp = NavigatorTransformData.Position - PlanetTransformData.Position;
		math::MVector3 NavigatorTangentialVelocity = math::MVector3::ProjectOntoPlane(NavigatorVelocity, NavigatorUp) * 20.0f;
		math::MVector3 NavigatorTangentialVelocityDirection = NavigatorTangentialVelocity.GetNormalized();
		if (!math::MVector3::IsValid(NavigatorTangentialVelocityDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialVelocityDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			NavigatorTangentialVelocityDirection = math::MVector3::ZeroVector();
		}

		PlanetNorthPole = math::MVector3::UpVector().GetRotatedBy(PlanetTransformData.Rotation);

		SphericalLocation = math::MQuaternion::RotationFromVectorToVector(PlanetNorthPole, NavigatorUp).GetNormalized();
		if (!math::MVector3::IsValid(math::MQuaternion::ToEuler(SphericalLocation)))
		{
			debug::Output(debug::EOutputType::Always, "Error: SphericalLocation for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			SphericalLocation = math::MQuaternion::Identity();
		}

		Direction = math::MQuaternion::RotationFromVectorToVector(NavigatorUp, NavigatorUp + NavigatorTangentialVelocityDirection).GetNormalized();
		if (!math::MQuaternion::IsValid(Direction))
		{
			debug::Output(debug::EOutputType::Always, "Error: Direction for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			Direction = math::MQuaternion::Identity();
		}

		if (PhysicalComp->GetPhysicalType() == EPhysicalType::Player)
		{
			math::MQuaternion NavigatorRotation = math::MQuaternion::RotationFromVectorToVector(
				math::MVector3::UpVector().GetRotatedBy(NavigatorTransformData.Rotation), 
				NavigatorUp.GetNormalized()).GetNormalized();
			float PitchRotation = math::MQuaternion::ToEuler(NavigatorRotation.GetConjugate()).Z;

			//math::MQuaternion NavigatorYawRotation = math::MQuaternion::RotationFromVectorToVector(
			//	math::MVector3::ForwardVector().GetRotatedBy(GAMEWORLD->GetPlayer()->FirstPersonCameraComp->GetCameraOrientation()), 
			//	NavigatorTangentialVelocityDirection);

			//math::MVector3 NavigatorYawRotationEuler = math::MQuaternion::ToEuler(NavigatorYawRotation);
			//debug::Output(debug::EOutputType::Always, "NavigatorYawRotationEuler: (%.2f, %.2f, %.2f)", NavigatorYawRotationEuler.X, NavigatorYawRotationEuler.Y, NavigatorYawRotationEuler.Z);


			//GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->RotateCameraPitchAndYaw(PitchRotation, 0.0f);
		}

		PlanetRadius = SpherePlanet->GetRadius();
		NavigatorTangentialSpeed = NavigatorTangentialVelocity.GetMagnitude();
		if (std::isinf(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
			SphericalLocation = math::MQuaternion::Identity();
		}

		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();

		EmbarkedPlanet->UpdateGlobalTransform();
	}
	void GPlanetNavigationComp::Disembark(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
	{
		debug::Output(debug::EOutputType::ToScreenFrameLife_B, "Actor_%s Disembark Planet_%s", this->GetActorRoot()->GetCharName(), EmbarkedPlanet->GetCharName());

		if(PhysicalComp->GetPhysicsType() != EPhysicsType::PlanetSurface)
		{
			return;
		}
		if (PhysicalComp->CheckOngoingCollision(InstigatingPhysicalComp))
		{
			return;
		}
		if (math::MVector3::IsZeroVector(Impulse))
		{
			return;
		}

		math::MVector3 NavigatorUp = (EmbarkedPlanet->GetGlobalTransformData().Position - GetGlobalTransformData().Position);

		if ((NavigatorUp + Impulse).GetMagnitude() > NavigatorUp.GetMagnitude())
		{
			debug::Output(debug::EOutputType::Physics, "%s 1 Still on the planet Disembark Canceled", this->GetActorRoot()->GetCharName());
		}

		math::MVector3 Impulse2 = Impulse;

		math::MVector3 TangentDirection = math::MVector3::ZeroVector();

		if (!math::MVector3::IsZeroVector(math::MQuaternion::ToEuler(Direction)))
		{
			TangentDirection = (NavigatorUp.GetRotatedBy(Direction) - NavigatorUp).GetNormalized();
			if (!math::MVector3::IsValid(TangentDirection))
			{
				debug::Output(debug::EOutputType::Always, "Error: GPlanetNavigationComp_%s created invalid TangentDirection", this->GetCharName());
			}

		}
		
		math::MVector3 Impulse3 = Impulse2 + (TangentDirection * -NavigatorTangentialSpeed * PhysicalComp->GetMass());

		PhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse);// Impulse3.GetNormalized()* Impulse.GetMagnitude());

		// Force planet to not trap disembarking body 
		PhysicalComp->AddOngoingCollisionBufferFrames(EmbarkedPlanet->GetPhysicalComp(), 1);
		
		PlanetNorthPole = math::MVector3::UpVector();
		SphericalLocation = math::MQuaternion::Identity();
		Direction = math::MQuaternion::Identity();
		PlanetRadius = 0.0f;
		NavigatorTangentialSpeed = 0.0f;

		PhysicalComp->SetPhysicsType(EPhysicsType::Space);

		EmbarkedPlanet->DettachActor((AActor*)GetActorRoot());
		EmbarkedPlanet = nullptr;
		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();
	}

	void GPlanetNavigationComp::AddTangentialAcceleration(math::MVector3 FrameAcceleration)
	{
		NavigatorTangentialFrameAcceleration = NavigatorTangentialFrameAcceleration + FrameAcceleration;
	}

	void GPlanetNavigationComp::ApplyTangentialAcceleration(float deltaTime)
	{
		math::MVector3 PlanetPosition = PlanetNorthPole.GetRotatedBy(SphericalLocation);
		math::MVector3 PlanetPosition2 = PlanetPosition.GetRotatedBy(Direction);

		math::MVector3 NavigatorTangentialDirection = math::MVector3::ProjectOntoPlane(PlanetPosition2 - PlanetPosition, PlanetPosition).GetNormalized();

		math::MVector3 NavigatorTangentialVelocity = NavigatorTangentialDirection * NavigatorTangentialSpeed;

		// Apply Input
		NavigatorTangentialVelocity = NavigatorTangentialVelocity + (NavigatorTangentialFrameAcceleration * deltaTime);
		if (std::isinf(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
			SphericalLocation = math::MQuaternion::Identity();
		}

		// Velocity + Friction
		math::MVector3 NavigatorTangentialFriction = math::MVector3::GetInverse(NavigatorTangentialVelocity)
			* (EmbarkedPlanet->GetPhysicalComp()->GetCoefficientOfFriction() + PhysicalComp->GetCoefficientOfFriction())
			* PlanetRadius;
		NavigatorTangentialVelocity = NavigatorTangentialVelocity + (NavigatorTangentialFriction * deltaTime);
		if (std::isinf(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
			SphericalLocation = math::MQuaternion::Identity();
		}

		NavigatorTangentialSpeed = NavigatorTangentialVelocity.GetMagnitude();
		if (std::isnan(NavigatorTangentialSpeed))
		{
			NavigatorTangentialSpeed = 0.001f;
		}
		Direction = math::MQuaternion::RotationFromVectorToVector(PlanetPosition, PlanetPosition + NavigatorTangentialVelocity).GetNormalized();

		if (!math::MQuaternion::IsValid(Direction))
		{
			Direction = math::MQuaternion::FromEuler(math::MVector3(0.01f, 0.0f, 0.0f));
		}
	}

	math::MTransformData GPlanetNavigationComp::GetLocalTransformData()
	{		
		math::MTransformData LocalTransformData = math::MTransformData::Identity();
		LocalTransformData.Position = (PlanetNorthPole * (PlanetRadius + GroundDisplacement)).GetRotatedBy(SphericalLocation.GetNormalized());
		LocalTransformData.Rotation = SphericalLocation.GetNormalized();
		return LocalTransformData;
	}

	APlanet* GPlanetNavigationComp::GetEmbarkedPlanet() const
	{
		return EmbarkedPlanet;
	}

	math::MVector3 GPlanetNavigationComp::GetNavigatorUp()
	{
		return PlanetNorthPole.GetRotatedBy(SphericalLocation.GetInverse());
	}
};
