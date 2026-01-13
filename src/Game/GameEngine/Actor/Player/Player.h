#ifndef _APLAYER_H
#define _APLAYER_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Actor/Effect/ParticleEffect.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Input/PlayerControllerComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Comp/Physics/PlayerArmComp.h"

namespace ge
{
	class APlayer : public AActor
	{
	protected:
		AParticleEffect* ParticleEffect = nullptr;

		GPlayerPhysicalComp* PhysicalComp = nullptr;
		GSphereShapeComp* ShapeComp = nullptr;

	public:
		GCameraComp* FirstPersonCameraComp = nullptr;
		GPlayerControllerComp* ControllerComp = nullptr;

		GPlanetNavigationComp* PlanetNavigationComp = nullptr;

		GPlayerArmComp* PlayerArmComp = nullptr;

	public:
		APlayer(const std::string& Name) 
			: 
			AActor(Name)
		{};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float PlayerRadius, math::MVector3 Color);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	};
};

#endif //_APLAYER_H