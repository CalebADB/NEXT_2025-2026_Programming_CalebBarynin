#include "TurretTrackComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GTurretTrackComp::Begin()
	{
		GComp::Begin();

		TorusShapeComp = GAMEWORLD->NewComp<GTorusShapeComp>(std::string("GolfBallShapeComp"));
		AttachComp(this, TorusShapeComp);
	}


	void GTurretTrackComp::Initialize(float Radius, float PlanetDisplacement, math::MVector3 Color)
	{
		this->Radius = Radius;
		this->PlanetDisplacement = PlanetDisplacement;

		TorusShapeComp->Initialize(Radius + PlanetDisplacement, true, Color, false);

		math::MTransformData TransformData = TorusShapeComp->GetLocalTransformData();
		TransformData.Stretch(math::MVector3(1.0f, 1.0f, 0.1f));
		TorusShapeComp->SetLocalTransformData(TransformData);
	}

	void GTurretTrackComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		UpdateTurrets(deltaTime);
	}

	void GTurretTrackComp::AddBlueyTurret(ATurret* Turret, math::MVector3 PlayerPlacement)
	{
		FBlueyTurretData BlueyTurretData = FBlueyTurretData();

		((AActor*)GetActorRoot())->AttachActor(Turret);

		BlueyTurretData.Turret = Turret;

		math::MVector3 PlacementDirection = math::MVector3::ProjectOntoPlane(PlayerPlacement, Axis).GetNormalized();		
		BlueyTurretData.SphericalLocation = math::MQuaternion::RotationFromVectorToVector(TrackOrigin, PlacementDirection).GetNormalized();
		
		BlueyTurrets.push_back(BlueyTurretData);
	}

	void GTurretTrackComp::UpdateTurrets(float deltaTime)
	{
		UpdateBlueyTurrets(deltaTime);
		UpdatePinkyTurrets(deltaTime);
	}
	
	void GTurretTrackComp::UpdateBlueyTurrets(float deltaTime)
	{
		for (int Idx = 0; Idx < BlueyTurrets.size(); Idx++)
		{	
			math::MTransformData TransformData = math::MTransformData::Identity();

			TransformData.Rotation = BlueyTurrets[Idx].SphericalLocation;
			TransformData.Position = (TrackOrigin * Radius).GetRotatedBy(TransformData.Rotation);

			BlueyTurrets[Idx].Turret->SetLocalTransformData(TransformData);
		}
	}
	
	void GTurretTrackComp::UpdatePinkyTurrets(float deltaTime)
	{
	}
}

