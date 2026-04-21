#ifndef _APLAYER_H
#define _APLAYER_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Actor/Effect/ParticleEffect.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Trigger/PlanetStore.h"
#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Input/PlayerInputComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Comp/Physics/PlayerBuildingArmComp.h"
#include "GameEngine/Comp/Scene/Turret/PlayerTurretArmComp.h"


namespace ge
{
	class APlayer : public AActor
	{
	private:
		EGameCameraType GameCameraType = EGameCameraType::ThirdPerson;
		GCameraComp* CameraComp = nullptr;

		bool bIsToggleSnapToTurretTrackPressed = false;
		bool bShouldToggleSnapToTurretTrack = false;
		bool bIsSnapToTurretTrack = false;

		int Money = 0;

	protected:
		FGameEntityData GameEntityData = FGameEntityData();

		AParticleEffect* ParticleEffect = nullptr;

		GPlayerPhysicalComp* PhysicalComp = nullptr;
		GSphereShapeComp* ShapeComp = nullptr;

		std::vector<APlanetStore*> PlanetStores;

	public:
		GPlanetNavigationComp* PlanetNavigationComp = nullptr;

		GPlayerInputComp* InputComp = nullptr;

		GPlayerBuildingArmComp* PlayerBuildingArmComp = nullptr;

		GPlayerTurretArmComp* PlayerTurretArmComp = nullptr;

	public:
		APlayer(const std::string& Name) 
			: 
			AActor(Name)
		{};

		virtual void Begin();
		void Initialize(std::string GameName, float Mass, math::MVector3 Velocity, float PlayerRadius, math::MVector3 Color);

		virtual void Destroy();

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();


	public:
		void SetActiveCamera(EGameCameraType GameCameraType);
		void SetInputType(EGameInputType GameInputType);
		void SetCameraType(EGameCameraType GameCameraType);
		GCameraComp* GetActiveCamera();

		void AddPlanetStore(APlanetStore* PlanetStore);

		void SetGameEntityData(FGameEntityData GameEntityData);

	private:
		void HandleSnapToTurretTrack();
		void HandleShouldToggleSnapToTurretTrackInput();

		void HandlePlanetStore();
	};
};

#endif //_APLAYER_H