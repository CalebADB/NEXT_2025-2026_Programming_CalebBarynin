#include "TurretTrackComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Turret/BlueyBlasterTurret.h"
#include "GameEngine/Actor/Turret/BlueyShotgunTurret.h"
#include "GameEngine/Actor/Turret/PinkyBlasterTurret.h"
#include "GameEngine/Actor/Turret/PinkyShotgunTurret.h"

namespace ge
{
	void GTurretTrackComp::Begin()
	{
		GComp::Begin();

		TorusShapeComp = GAMEWORLD->NewComp<GTorusShapeComp>(std::string("DefenseForceBallShapeComp"));
		AttachComp(this, TorusShapeComp);
	}


	void GTurretTrackComp::Initialize(float Radius, math::MVector3 Axis, math::MVector3 Color)
	{
		this->Axis = Axis;
		this->Radius = Radius;

		TorusShapeComp->Initialize(Radius + PlanetDisplacement, true, Color, false);

		TrackRotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::ForwardVector(), Axis).GetNormalized();

		math::MTransformData TransformData = TorusShapeComp->GetLocalTransformData();
		TransformData.Rotation = TrackRotation;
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
		return GetNearestTrackLocalPosition(Position).GetNormalized() * Radius;
	}

	math::MVector3 GTurretTrackComp::GetNearestTrackLocalPosition(math::MVector3 Position)
	{
		math::MVector3 PlanetCenter = GetGlobalTransformData().Position;
		math::MVector3 LocalPlanetPosition = Position - PlanetCenter;

		return math::MVector3::ProjectOntoPlane(LocalPlanetPosition, Axis);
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
		case ETurretType::BlueyBlaster:
			Turret = GAMEWORLD->SpawnActor<ABlueyBlasterTurret>(std::string("BlueyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
			((ABlueyBlasterTurret*)Turret)->Initialize();
			Turret->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyBlasterBulletEntityData);
			break;
		case ETurretType::BlueyShotgun:
			Turret = GAMEWORLD->SpawnActor<ABlueyShotgunTurret>(std::string("BlueyShotgunTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
			((ABlueyShotgunTurret*)Turret)->Initialize();
			Turret->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyShotgunTurretEntityData);
			break;
		case ETurretType::Null:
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

	void GTurretTrackComp::PlacePinkyTurret(ETurretType TurretType, float Radius, float DegreeAngle, float DegreeSpeed, float DegreeOffset)
	{
		ATurret* Turret = nullptr;
		switch (TurretType)
		{
		case ETurretType::PinkyBlaster:
			Turret = GAMEWORLD->SpawnActor<APinkyBlasterTurret>(std::string("PinkyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
			((APinkyBlasterTurret*)Turret)->Initialize();
			Turret->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->PinkyBlasterTurretEntityData);
			break;
		case ETurretType::PinkyShotgun:
			Turret = GAMEWORLD->SpawnActor<APinkyShotgunTurret>(std::string("PinkyShotgunTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
			((APinkyShotgunTurret*)Turret)->Initialize();
			Turret->SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->PinkyShotgunTurretEntityData);
			break;
		}

		if (Turret == nullptr)
		{
			debug::Output(debug::EOutputType::Always, "Error: Turret is nullptr");
			return;
		}

		FPinkyTurretTrackData PinkyTurretData = FPinkyTurretTrackData();
		PinkyTurretData.Turret = Turret;
		PinkyTurretData.AngularLocation = DegreeAngle;
		math::MVector3 DebugVector = TrackOrigin.GetRotatedBy(math::MQuaternion::FromAxisAngle(Axis, PinkyTurretData.AngularLocation));
		PinkyTurretData.RotationalOffset = math::MQuaternion::FromAxisAngle(Axis, DegreeOffset * math::M_DEG_TO_RAD);
		PinkyTurretData.RadianSpeed = DegreeSpeed * math::M_DEG_TO_RAD;
		PinkyTurretData.Distance = Radius;
		PinkyTurrets.push_back(PinkyTurretData);

		((AActor*)GetActorRoot())->AttachActor(Turret);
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
		for (int Idx = 0; Idx < PinkyTurrets.size(); Idx++)
		{
			math::MTransformData TransformData = math::MTransformData::Identity();

			PinkyTurrets[Idx].AngularLocation += PinkyTurrets[Idx].RadianSpeed * deltaTime;
			
			TransformData.Rotation = math::MQuaternion::FromAxisAngle(Axis, PinkyTurrets[Idx].AngularLocation) * TrackRotation;
			TransformData.Position = (TrackOrigin * PinkyTurrets[Idx].Distance).GetRotatedBy(TransformData.Rotation).GetRotatedBy(PinkyTurrets[Idx].RotationalOffset);

			PinkyTurrets[Idx].Turret->SetLocalTransformData(TransformData);
		}
	}
}

