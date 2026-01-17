#ifndef _GTURRETTRACKCOMP_H
#define _GTURRETTRACKCOMP_H

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Planet/Planet.h"

#include "GameEngine/Actor/Projectile/GolfBall.h"


namespace ge
{
	class GTurretTrackComp : public GComp
	{
	private:
		GCameraComp* CameraComp = nullptr;
		GPlanetNavigationComp* PlanetNavigationComp = nullptr;
		bool bIsHoldingGolfBall = false;
		bool bIsOnValidLaunchPlanet = false;
		APlanet* LaunchPlanet = nullptr;
		int ThrowCount = 0;

		float MinThrowMagnitude = 3.f;
		float MaxThrowMagnitude = 50.0f;
		float ThrowMagnitude = 0.0f;
		float WindUpRate = 10.0f;

	public:
		GTurretTrackComp(const std::string& Name)
			:
			GComp(Name)
		{
		}
		void Initialize(GCameraComp* CameraComp, GPlanetNavigationComp* PlanetNavigationComp);

	protected:
		virtual void Update(float deltaTime);

	public:
		bool AttemptPickUpGolfBall(GPhysicalComp* PhysicalComp);
		bool GetIsHoldingGolfBall() { return bIsHoldingGolfBall; };
		bool GetIsOnValidLaunchPlanet() const { return bIsOnValidLaunchPlanet; };
		int GetThrowCount() { return ThrowCount; };
		float GetThrowMagnitude() { return ThrowMagnitude; };
		float GetMaxThrowMagnitude() { return MaxThrowMagnitude; };
		void SetMaxThrowMagnitude(float MaxThrowMagnitude);
		void SetWindUpRate(float WindUpRate);

	private:
		void HandleIsOnValidLaunchPlanet();
		void HandleGolfBall(float deltaTime);
		void Throw();
	};
};

#endif //_GTURRETTRACKCOMP_H