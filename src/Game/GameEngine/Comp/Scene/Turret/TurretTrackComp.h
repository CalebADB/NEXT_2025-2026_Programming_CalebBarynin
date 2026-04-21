#ifndef _GTURRETTRACKCOMP_H
#define _GTURRETTRACKCOMP_H

#include <vector>

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Actor/Turret/Turret.h"
#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	class FBlueyTurretTrackData
	{
	public:
		ATurret* Turret = nullptr;

		math::MQuaternion SphericalLocation = math::MQuaternion::Identity();
	};

	class FPinkyTurretTrackData
	{
	public:
		ATurret* Turret = nullptr;

		float AngularLocation = 0;
		
		math::MQuaternion RotationalOffset = math::MQuaternion::Identity();

		float RadianSpeed = 0.0f;
		float Distance = 0.0f;
	};

	class GTurretTrackComp : public GComp
	{
	private:
		GTorusShapeComp* TorusShapeComp = nullptr;
		float Radius = 0.0f;
		float PlanetDisplacement = 0.5f;

		math::MVector3 TrackOrigin = math::MVector3::UpVector();
		math::MVector3 Axis = math::MVector3::ForwardVector();
		math::MQuaternion TrackRotation = math::MQuaternion::Identity(); 

	public:
		std::vector<FBlueyTurretTrackData> BlueyTurrets;
		std::vector<FPinkyTurretTrackData> PinkyTurrets;

	public:
		GTurretTrackComp(const std::string& Name)
			:
			GComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(float Radius, math::MVector3 Axis, math::MVector3 Color);

	protected:
		virtual void Update(float deltaTime);

	public:
		math::MVector3 GetAxis();
		float GetShortestBlueyTrackDistance(math::MVector3 Position);
		math::MVector3 GetNearestBlueyTrackLocalPosition(math::MVector3 Position);
		math::MVector3 GetNearestTrackLocalPosition(math::MVector3 Position);
		bool AttemptPlaceBlueyTurret(ETurretType TurretType, math::MVector3 Position);
		void PlacePinkyTurret(ETurretType TurretType, float Radius, float DegreeAngle, float DegreeSpeed = 0.0f, float DegreeOffset = 0.0f);

	private:
		void UpdateTurrets(float deltaTime);
		void UpdateBlueyTurrets(float deltaTime);
		void UpdatePinkyTurrets(float deltaTime);
	};
};

#endif //_GTURRETTRACKCOMP_H