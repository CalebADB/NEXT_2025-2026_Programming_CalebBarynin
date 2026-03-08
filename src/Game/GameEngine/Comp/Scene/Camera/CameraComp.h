#ifndef _GCAMERACOMP_H
#define _GCAMERACOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Scene/SceneComp.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"

namespace ge
{
	class GCameraComp : public GSceneComp
	{
	private:

		math::MVector3 DefaultCameraUp = math::MVector3::UpVector();
		math::MVector3 CameraUp = DefaultCameraUp;

		EGameInputType GameInputType = EGameInputType::Cursor;
		EGameCameraType GameCameraType = EGameCameraType::ThirdPerson;

		float CursorSensitivity = 0.25;
		math::MVector2 CursorPosition = math::MVector2::ZeroVector();
		math::MVector2 LastCursorPosition = math::MVector2::ZeroVector();
		math::MVector2 CursorDelta = math::MVector2::ZeroVector();

		float ControllerSensitivity = 10.0f;
		math::MVector2 ControllerDelta = math::MVector2::ZeroVector();

		float CameraPitch = 0.1;
		float CameraPitchBound = math::M_DEG90 - 0.01f;
		float CameraYaw = 0;

		math::MQuaternion CameraOrientation = math::MQuaternion::Identity();

		float FirstPersonCameraDistanceMax = 0.1f;
		float ThirdPersonCameraDistanceMax = 10.0f;

		bool bIsSnapToTurretTrack = false;
		math::MVector3 TurretTrackAxis = math::MVector3::ZeroVector();
		math::MVector3 PlanetPosition = math::MVector3::ZeroVector();
		float TurretTrackRenderDistance = 40.0f;


	public:
		GCameraComp(const std::string& Name) 
			: 
			GSceneComp(Name)
		{};

		virtual void Begin();
	
	protected:
		virtual void Update(float deltaTime);

	public:
		void SetCameraInputType(EGameInputType GameInputType);
		void SetCameraType(EGameCameraType GameCameraType);
		void SetIsSnapToTurretTrack(bool bIsSnapToTurretTrack);
		void SetTurretTrackRenderData(math::MVector3 TurretTrackAxis, math::MVector3 TurretTrackCameraUp, math::MVector3 PlanetPosition);
		void ResetTurretTrackRenderData();
		math::MQuaternion GetCameraOrientation() const { return CameraOrientation; }
		math::MTransformData GetRenderCameraGlobalTransform();
		EGameCameraType GetCameraType();
		void RotateCameraPitchAndYaw(float PitchRotation, float YawRotation);



	private:
		void HandleInput(float deltaTime);
		void RotateCameraPitchAndYawFromCursor(float deltaTime);
		void RotateCameraPitchAndYawFromController(float deltaTime);
		void UpdateCameraOrientation();

	};
};

#endif //_GCAMERACOMP_H