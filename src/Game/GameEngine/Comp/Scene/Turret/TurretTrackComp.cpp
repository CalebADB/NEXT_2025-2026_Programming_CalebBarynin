#include "TurretTrackComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Turret/BlueyBlasterTurret.h"

namespace ge
{
	void GTurretTrackComp::Begin()
	{
		GComp::Begin();

		TorusShapeComp = GAMEWORLD->NewComp<GTorusShapeComp>(std::string("GolfBallShapeComp"));
		AttachComp(this, TorusShapeComp);
	}


	void GTurretTrackComp::Initialize(float Radius, math::MVector3 Color)
	{
		this->Radius = Radius;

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

	math::MVector3 GTurretTrackComp::GetAxis()
	{
		return Axis;
	}

	float GTurretTrackComp::GetShortestBlueyTrackDistance(math::MVector3 Position)
	{
		math::MVector3 NearestBlueyTrackLocalPosition = GetNearestBlueyTrackLocalPosition(Position);

		math::MVector3 PlanetCenter = GetGlobalTransformData().Position;
		math::MVector3 LocalPlanetPosition = (Position - PlanetCenter);

		return (LocalPlanetPosition - NearestBlueyTrackLocalPosition).GetMagnitude();
	}


	math::MVector3 GTurretTrackComp::GetNearestBlueyTrackLocalPosition(math::MVector3 Position)
	{
		math::MVector3 PlanetCenter = GetGlobalTransformData().Position;
		math::MVector3 LocalPlanetPosition = Position - PlanetCenter;

		math::MVector3 TrackPositionDirection = math::MVector3::ProjectOntoPlane(LocalPlanetPosition, Axis).GetNormalized();

		return TrackPositionDirection * Radius;
	}


	bool GTurretTrackComp::AttemptPlaceBlueyTurret(ETurretType TurretType, math::MVector3 Position)
	{
		float DistanceToTrack = GetShortestBlueyTrackDistance(Position);

		if (DistanceToTrack > 2.0f)
		{
			debug::Output(debug::EOutputType::ToScreen, "DistanceToTrack_%.02f. Turret too far", DistanceToTrack);
			return false;
		}

		ATurret* Turret = nullptr;
		switch (TurretType)
		{
		case ge::ETurretType::BlueyBlaster:
			Turret = GAMEWORLD->SpawnActor<ABlueyBlasterTurret>(std::string("BlueyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
			((ABlueyBlasterTurret*)Turret)->Initialize();

			break;
		case ge::ETurretType::Null:
			break;
		}

		if (Turret == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "Error: Turret is nullptr");
			return false;
		}


		math::MVector3 BlueyTrackLocalPosition = GetNearestBlueyTrackLocalPosition(Position);

		FBlueyTurretTrackData BlueyTurretData = FBlueyTurretTrackData();
		BlueyTurretData.Turret = Turret;
		BlueyTurretData.SphericalLocation = math::MQuaternion::RotationFromVectorToVector(TrackOrigin, BlueyTrackLocalPosition.GetNormalized()).GetNormalized();
		BlueyTurrets.push_back(BlueyTurretData);

		((AActor*)GetActorRoot())->AttachActor(Turret);

		return true;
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

