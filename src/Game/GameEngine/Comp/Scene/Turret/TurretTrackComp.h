#ifndef _GTURRETTRACKCOMP_H
#define _GTURRETTRACKCOMP_H

#include <vector>

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Planet/Planet.h"

#include "GameEngine/Actor/Turret/Turret.h"

namespace ge
{
	class FBlueyTurretData
	{
	public:
		ATurret* Turret = nullptr;

		math::MQuaternion SphericalLocation = math::MQuaternion::Identity();
	};

	class GTurretTrackComp : public GComp
	{
	private:
		GTorusShapeComp* TorusShapeComp = nullptr;
		float Radius = 0.0f;
		float PlanetDisplacement = 0.0f;

		math::MVector3 TrackOrigin = math::MVector3::UpVector();
		math::MVector3 Axis = math::MVector3::ForwardVector();

		std::vector<FBlueyTurretData> BlueyTurrets;

	public:
		GTurretTrackComp(const std::string& Name)
			:
			GComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(float Radius, float PlanetDisplacement, math::MVector3 Color);

	protected:
		virtual void Update(float deltaTime);

	public:
		void AddBlueyTurret(ATurret* Turret, math::MVector3 PlayerPlacement);

	private:
		void UpdateTurrets(float deltaTime);
		void UpdateBlueyTurrets(float deltaTime);
		void UpdatePinkyTurrets(float deltaTime);
	};
};

#endif //_GTURRETTRACKCOMP_H