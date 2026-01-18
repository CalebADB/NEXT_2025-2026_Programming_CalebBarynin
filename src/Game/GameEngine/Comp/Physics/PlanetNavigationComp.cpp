#include "PlanetNavigationComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Planet/Planet.h"
#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"
#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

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

		if (!GetIsEmbarked())
		{
			return;
		}

		ApplyTangentialAcceleration(deltaTime);

	}
	void GPlanetNavigationComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemovePlanetNavigationComp(this);

		GComp::Destroy();
	}
	void GPlanetNavigationComp::EmbarkOn(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 NavigatorVelocity)
	{		
		GPlanetPhysicalComp* PlanetPhysicalComp = (GPlanetPhysicalComp*)InstigatingPhysicalComp;
		if (PlanetPhysicalComp == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "Error: InstigatingPhysicalComp from Actor_%s is not GPlanetPhysicalComp", InstigatingPhysicalComp->GetActorRoot()->GetCharName());
			return;
		}

		if (PhysicalComp->CheckOngoingCollision(PlanetPhysicalComp))
		{
			debug::Output(debug::EOutputType::ToScreenFrameLife_B, "Actor_%s is still colliding with Planet_%s", this->GetActorRoot()->GetCharName(), PlanetPhysicalComp->GetActorRoot()->GetCharName());
			return;
		}
		
		math::MVector3 EmbarkerToPlanetGlobal = PlanetPhysicalComp->GetActorRoot()->GetGlobalTransformData().Position - this->GetGlobalTransformData().Position;

		if (math::MVector3::IsZeroVector(NavigatorVelocity))
		{
			NavigatorVelocity = EmbarkerToPlanetGlobal.GetRotatedBy(math::MQuaternion::FromEuler(math::MVector3(0.1f, 0.1f, 0.1f))).GetNormalized() * 0.1f;
		}

		math::MVector3 NavigatorVelocityDirection = NavigatorVelocity.GetNormalized();
		if (!math::MVector3::IsValid(NavigatorVelocityDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: GPlanetNavigationComp_%s created invalid NavigatorVelocityDirection", this->GetCharName());
		}

		if ((EmbarkerToPlanetGlobal + (NavigatorVelocityDirection * 0.01f)).GetMagnitude() < EmbarkerToPlanetGlobal.GetMagnitude())
		{
			return;
		}

		ASpherePlanet* Planet = ((ASpherePlanet*)PlanetPhysicalComp->GetActorRoot());
		if (Planet == nullptr)
		{
			return;
		}

		// Validation Complete
		debug::Output(debug::EOutputType::ToScreen, "Actor_%s EmbarkOn Planet_%s", this->GetActorRoot()->GetCharName(), PlanetPhysicalComp->GetActorRoot()->GetCharName());

		EmbarkedPlanetPhysicalComp = PlanetPhysicalComp;
		AActor* Navigator = (AActor*)GetActorRoot();
		Planet->AttachActor(Navigator);
		PlanetRadius = Planet->GetRadius();

		PhysicalComp->SetPhysicsType(EPhysicsType::PlanetSurface);

		math::MTransformData NavigatorTransformData = Navigator->GetGlobalTransformData();
		math::MTransformData PlanetTransformData = Planet->GetGlobalTransformData();
		math::MVector3 NavigatorUp = NavigatorTransformData.Position - PlanetTransformData.Position;
		math::MVector3 NavigatorTangentialVelocity = math::MVector3::ProjectOntoPlane(NavigatorVelocity, NavigatorUp);

		if (math::MVector3::IsZeroVector(NavigatorTangentialVelocity))
		{
			NavigatorTangentialVelocity = NavigatorUp.GetRotatedBy(math::MQuaternion::FromEuler(math::MVector3(0.1f, 0.1f, 0.1f))).GetNormalized() * 0.1f;
		}

		math::MVector3 NavigatorTangentialDirection = NavigatorTangentialVelocity.GetNormalized();
		if (!math::MVector3::IsValid(NavigatorTangentialDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialVelocityDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}

		NavigatorTangentialSpeed = NavigatorTangentialVelocity.GetMagnitude();
		if (std::isinf(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
		}

		math::MVector3 RotationAxis = NavigatorUp.GetCrossProduct(NavigatorTangentialVelocity).GetNormalized();

		if (!math::MVector3::IsValid(RotationAxis))
		{
			debug::Output(debug::EOutputType::Always, "Error: RotationAxis for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}

		AngularDirection = math::MQuaternion::FromAxisAngle(RotationAxis, 1 / math::M_DEG_TO_RAD).GetNormalized();

		PlanetNorthPole = math::MVector3::UpVector().GetRotatedBy(PlanetTransformData.Rotation);

		SphericalLocation = math::MQuaternion::RotationFromVectorToVector(PlanetNorthPole, NavigatorUp).GetNormalized();
		if (!math::MVector3::IsValid(math::MQuaternion::ToEuler(SphericalLocation)))
		{
			debug::Output(debug::EOutputType::Always, "Error: SphericalLocation for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			SphericalLocation = math::MQuaternion::Identity();
		}

		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();

		((AActor*)EmbarkedPlanetPhysicalComp->GetActorRoot())->UpdateGlobalTransform();
	}


	void GPlanetNavigationComp::AddEmbarkedLinearImpulse(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
	{
		if (PhysicalComp->GetPhysicsType() != EPhysicsType::PlanetSurface)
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

		math::MVector3 NavigatorUp = PlanetNorthPole.GetRotatedBy(SphericalLocation);
		math::MVector3 LocalizedImpulse = Impulse;
		debug::Output(debug::EOutputType::ToScreen, "___________________________");
		debug::Output(debug::EOutputType::ToScreen, "NavigatorUp_(%.02f, %.02f, %.02f)",
			NavigatorUp.X, NavigatorUp.Y, NavigatorUp.Z);
		debug::Output(debug::EOutputType::ToScreen, "Impulse_(%.02f, %.02f, %.02f)",
			Impulse.X, Impulse.Y, Impulse.Z);
		debug::Output(debug::EOutputType::ToScreen, "Actor_%s Disembark Planet_%s, Mag1_%.02f > Mag1_%.02f",
			this->GetActorRoot()->GetCharName(), EmbarkedPlanetPhysicalComp->GetActorRoot()->GetCharName(),
			(NavigatorUp + (LocalizedImpulse.GetNormalized())).GetMagnitude(), NavigatorUp.GetMagnitude());


		if ((NavigatorUp - (Impulse)).GetMagnitude() > NavigatorUp.GetMagnitude())
		{
			math::MVector3 NavigatorTangentialVelocity = math::MVector3::ProjectOntoPlane(Impulse, NavigatorUp);
			math::MVector3 NavigatorTangentialDirection = NavigatorTangentialVelocity.GetNormalized();
			if (!math::MVector3::IsValid(NavigatorTangentialDirection))
			{
				debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialVelocityDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			}

			NavigatorTangentialSpeed = NavigatorTangentialVelocity.GetMagnitude();
			if (std::isinf(NavigatorTangentialSpeed))
			{
				debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
			}

			math::MVector3 RotationAxis = NavigatorUp.GetCrossProduct(NavigatorTangentialVelocity).GetNormalized();

			if (!math::MVector3::IsValid(RotationAxis))
			{
				debug::Output(debug::EOutputType::Always, "Error: RotationAxis for GPlanetNavigationComp_%s is invalid", this->GetCharName());
			}

			AngularDirection = math::MQuaternion::FromAxisAngle(RotationAxis, 1 / math::M_DEG_TO_RAD).GetNormalized();
			return;
		}
		else
		{
			Disembark(InstigatingPhysicalComp, Impulse);
		}
	}

	void GPlanetNavigationComp::Disembark(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
	{
		debug::Output(debug::EOutputType::ToScreen, "Actor_%s Disembark Planet_%s", this->GetActorRoot()->GetCharName(), EmbarkedPlanetPhysicalComp->GetActorRoot()->GetCharName());

		math::MVector3 RadialPosition = PlanetNorthPole.GetRotatedBy(SphericalLocation);
		math::MVector3 NextRadialPosition = RadialPosition.GetRotatedBy(AngularDirection);

		math::MVector3 NavigatorTangentialDirection = math::MVector3::ProjectOntoPlane(NextRadialPosition - RadialPosition, RadialPosition).GetNormalized();

		if (!math::MVector3::IsValid(NavigatorTangentialDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}

		
		math::MVector3 NavigatorTangentialVelocity = NavigatorTangentialDirection * NavigatorTangentialSpeed;
		float ImpulseMagnitude = Impulse.GetMagnitude();
		math::MVector3 DisembarkImpulse = (Impulse + NavigatorTangentialVelocity).GetNormalized() * ImpulseMagnitude;

		PhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, DisembarkImpulse);

		// Use in case of bugs
		//if (PhysicalComp->GetPhysicalType() == EPhysicalType::Player)
		//{
		//	math::MVector3 NavigatorTangentialVelocity = NavigatorTangentialDirection * NavigatorTangentialSpeed;
		//	float ImpulseMagnitude = Impulse.GetMagnitude();
		//	math::MVector3 DisembarkImpulse = (Impulse + NavigatorTangentialVelocity).GetNormalized() * ImpulseMagnitude;

		//	PhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, DisembarkImpulse);
		//}
		//else
		//{
		//	PhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse);
		//}

		// Force planet to not trap disembarking body 
		PhysicalComp->AddOngoingCollisionBufferFrames(EmbarkedPlanetPhysicalComp, 1);
		
		PlanetNorthPole = math::MVector3::UpVector();
		SphericalLocation = math::MQuaternion::Identity();
		AngularDirection = math::MQuaternion::Identity();
		PlanetRadius = 0.0f;
		NavigatorTangentialSpeed = 0.0f;

		PhysicalComp->SetPhysicsType(EPhysicsType::Space);

		((AActor*)EmbarkedPlanetPhysicalComp->GetActorRoot())->DettachActor((AActor*)GetActorRoot());
		EmbarkedPlanetPhysicalComp = nullptr;
		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();
	}

	void GPlanetNavigationComp::AttemptSnapToTurretTrack()
	{
		if (!GetIsEmbarked())
		{
			return;
		}

		ADefenseForcePlanet* DefenseForcePlanet = ((ADefenseForcePlanet*)EmbarkedPlanetPhysicalComp->GetActorRoot());
		if (DefenseForcePlanet == nullptr)
		{
			return;
		}
	}

	void GPlanetNavigationComp::AddTangentialAcceleration(math::MVector3 FrameAcceleration)
	{
		NavigatorTangentialFrameAcceleration = NavigatorTangentialFrameAcceleration + FrameAcceleration;
	}

	void GPlanetNavigationComp::ApplyTangentialAcceleration(float deltaTime)
	{
		math::MVector3 RadialPosition = PlanetNorthPole.GetRotatedBy(SphericalLocation);
		math::MVector3 NextRadialPosition = RadialPosition.GetRotatedBy(AngularDirection);

		math::MVector3 NavigatorTangentialDirection = math::MVector3::ProjectOntoPlane(NextRadialPosition - RadialPosition, RadialPosition).GetNormalized();

		if (!math::MVector3::IsValid(NavigatorTangentialDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialDirection for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}

		math::MVector3 NavigatorTangentialVelocity = NavigatorTangentialDirection * NavigatorTangentialSpeed;

		// Apply Input
		NavigatorTangentialVelocity = NavigatorTangentialVelocity + (NavigatorTangentialFrameAcceleration * deltaTime);

		if (!math::MVector3::IsValid(NavigatorTangentialVelocity))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialVelocity for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}

		NavigatorTangentialDirection = NavigatorTangentialVelocity.GetNormalized();

		NavigatorTangentialSpeed = NavigatorTangentialVelocity.GetMagnitude();

		// Velocity + Friction
		float NavigatorTangentialFriction = NavigatorTangentialSpeed * ((EmbarkedPlanetPhysicalComp->GetCoefficientOfFriction() + PhysicalComp->GetCoefficientOfFriction()) / 2);
		NavigatorTangentialSpeed -= (NavigatorTangentialFriction * deltaTime);

		if (std::isinf(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
		}
		if (std::isnan(NavigatorTangentialSpeed))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is NaN", this->GetCharName());
		}

		PhysicalComp->SetPlanetSurfaceVelocity(NavigatorTangentialVelocity);

		if (NavigatorTangentialSpeed < 0.1f)
		{ 
			return;
		}

		math::MVector3 RotationAxis = RadialPosition.GetCrossProduct(NavigatorTangentialVelocity).GetNormalized();

		if (!math::MVector3::IsValid(RotationAxis))
		{
			debug::Output(debug::EOutputType::Always, "Error: RotationAxis for GPlanetNavigationComp_%s is invalid", this->GetCharName());
		}
		
		float AngularDisplacement = (NavigatorTangentialSpeed * deltaTime) / (PlanetRadius + GroundDisplacement);
		if (std::isinf(AngularDisplacement))
		{
			debug::Output(debug::EOutputType::Always, "Error: NavigatorTangentialSpeed for GPlanetNavigationComp_%s is inf", this->GetCharName());
		}

		AngularDirection = math::MQuaternion::FromAxisAngle(RotationAxis, 1 / math::M_DEG_TO_RAD).GetNormalized();
		math::MQuaternion AngularRotationDisplacement = math::MQuaternion::FromAxisAngle(RotationAxis, AngularDisplacement).GetNormalized();

		SphericalLocation = (AngularRotationDisplacement * SphericalLocation).GetNormalized();

		PhysicalComp->SetPlanetSurfaceVelocity(NavigatorTangentialVelocity);

		NavigatorTangentialFrameAcceleration = math::MVector3::ZeroVector();
	}

	math::MTransformData GPlanetNavigationComp::GetLocalTransformData()
	{		
		math::MTransformData LocalTransformData = math::MTransformData::Identity();
		LocalTransformData.Position = (PlanetNorthPole * (PlanetRadius + GroundDisplacement)).GetRotatedBy(SphericalLocation.GetNormalized());
		LocalTransformData.Rotation = SphericalLocation.GetNormalized();
		return LocalTransformData;
	}

	GPlanetPhysicalComp* GPlanetNavigationComp::GetEmbarkedPlanetPhysicalComp() const
	{
		return EmbarkedPlanetPhysicalComp;
	}

	math::MVector3 GPlanetNavigationComp::GetNavigatorUp()
	{
		return PlanetNorthPole.GetRotatedBy(SphericalLocation.GetInverse());
	}
};
