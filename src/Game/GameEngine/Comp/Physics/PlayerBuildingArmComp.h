#ifndef _GPLAYERBUILDINGARMCOMP_H
#define _GPLAYERBUILDINGARMCOMP_H

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"

#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"
#include "GameEngine/Comp/Scene/Mesh/CubeMeshComp.h"
#include "GameEngine/Actor/Turret/Turret.h"

namespace ge
{
	class GPlayerBuildingArmComp : public GComp
	{
	private:
		GCameraComp* CameraComp = nullptr;

		std::vector<ADefenseForcePlanet*> UnlockedDefenseForcePlanets;

		GCubeMeshComp* FrameMeshComp = nullptr;

		bool bIsHoldingTurretFrame = false;
		bool bIsPlaceTurretPressed = false;
		bool bShouldAttemptPlaceTurret = false;
		ETurretType TurretType = ETurretType::Null;

		float FrameSize = 1.2f;
		math::MVector3 FirstPersonFrameHoldingDisplacement = math::MVector3(0.0f, 0.0f, 4.0f);
		math::MVector3 ThirdPersonFrameHoldingDisplacement = math::MVector3(0.0f, 1.5f, 4.0f);
		math::MVector3 StandbyColor = math::MVector3::GetColorYellowKhaki();
		math::MVector3 BadPlacementColor = math::MVector3::GetColorRed();
		float MinFrameToDefenseForcePlanetDistance = 50.0f;

		bool DebugPressed = false;

		float bIsBadPlacementColor = true;
		float BadPlacementColorPeriod = 0.5f;
		float BadPlacementColorTimeRemaining = false;


	public:
		GPlayerBuildingArmComp(const std::string& Name)
			:
			GComp(Name)
		{
		}
		virtual void Begin();

		void Initialize(GCameraComp* CameraComp);

	protected:
		virtual void Update(float deltaTime);

	public:
		void TakeTurretFrame(ETurretType TurretType);
		void UnlockDefenseForcePlanet(ADefenseForcePlanet* DefenseForcePlanet);
		bool GetIsHoldingTurretFrame() { return bIsHoldingTurretFrame; }
		
	private:
		void HandleBuilding(float deltaTime);
		void HandleInput();
		void HandleFrame();
		void HandleBadPlacement(float deltaTime);

		bool AttemptPlaceTurret();


	};
};

#endif //_GPLAYERBUILDINGARMCOMP_H