#ifndef _GCAMERACOMP_H
#define _GCAMERACOMP_H

#include "GameEngine/Comp/Scene/SceneComp.h"

namespace ge
{
	class GCameraComp : public GSceneComp
	{
	private:
		math::MVector3 CameraUp = math::MVector3::UpVector();

		float CursorSensitivity = 0.25;
		float ControllerSensitivity = 10.0f;

		float CameraPitch = 0.1;
		float CameraYaw = 0;
		math::MQuaternion CameraOrientation = math::MQuaternion::Identity();

		bool bIsMouseCaptured = false;


	public:
		GCameraComp(const std::string& Name) 
			: 
			GSceneComp(Name)
		{};

		virtual void Begin();
	
	protected:
		virtual void Update(float deltaTime);

	public:
		math::MQuaternion GetCameraOrientation() const { return CameraOrientation; }
		void RotateCameraPitchAndYaw(float PitchRotation, float YawRotation);
		void RotateCameraPitchAndYawFromCursor(float deltaTime, math::MVector2 CursorDelta);
		void RotateCameraPitchAndYawFromController(float deltaTime, math::MVector2 ControllerDeltaX);

	private:
		void UpdateCameraOrientation();

	};
};

#endif //_GCAMERACOMP_H