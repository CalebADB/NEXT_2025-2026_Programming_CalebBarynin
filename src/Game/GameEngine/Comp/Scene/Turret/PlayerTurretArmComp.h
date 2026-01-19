#ifndef _GPLAYERTURRETARMCOMP_H
#define _GPLAYERTURRETARMCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Turret/TurretMuzzleComp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"
#include "GameEngine/Comp/Scene/Mesh/CubeMeshComp.h"
#include "GameEngine/Actor/Turret/Turret.h"

namespace ge
{
	class GPlayerTurretArmComp : public GComp
	{
		GCameraComp* CameraComp = nullptr;

		std::vector<ADefenseForcePlanet*> UnlockedDefenseForcePlanets;

		GTurretMuzzleComp* TurretMuzzleComp = nullptr;

		bool bIsFireTurret = false;
		ETurretType TurretType = ETurretType::Null;

		float FrameSize = 1.2f;
		math::MVector3 MuzzleDirection = math::MVector3::ForwardVector();
		float MuzzleDistance = 2.0f;
		math::MQuaternion ThirdPersonMuzzleRotationDisplacement = math::MQuaternion::Identity();
		math::MVector3 StandbyColor = math::MVector3::GetColorYellowKhaki();
		math::MVector3 BadPlacementColor = math::MVector3::GetColorRed();
		float MinFrameToDefenseForcePlanetDistance = 50.0f;

		bool bIsOnTrack = false;

	public:
		GPlayerTurretArmComp(const std::string& Name)
			:
			GComp(Name)
		{
		}
		virtual void Begin();

		void Initialize(GCameraComp* CameraComp);

	protected:
		virtual void Update(float deltaTime);

	public:
		void SetIsOnTrack(bool bIsOnTrack);

	private:
		void HandleTurretMuzzle(float deltaTime);
		void HandleInput();
		void HandleMuzzlePosition();
	};
};

#endif //_GPLAYERTURRETARMCOMP_H