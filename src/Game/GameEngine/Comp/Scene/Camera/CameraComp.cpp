#include "CameraComp.h"

namespace ge
{
    void GCameraComp::Begin()
    {
        GSceneComp::Begin();
    }

    void GCameraComp::Update(float deltaTime)
    {
        GSceneComp::Update(deltaTime);

        UpdateCameraOrientation();
    }

    void GCameraComp::RotateCameraPitchAndYaw(float PitchRotation, float YawRotation)
    {
        if (CameraPitch + PitchRotation < math::M_DEG90
            &&
            CameraPitch + PitchRotation > -math::M_DEG90)
        {
            CameraPitch += PitchRotation;
        }
        else
        {
            CameraPitch = math::M_DEG90;
            //if (PitchRotation > math::M_DEG90)
            //{
            //    CameraPitch = -(CameraPitch + (PitchRotation - math::M_DEG180));

            //}
            //else if (PitchRotation < -math::M_DEG90)
            //{
            //    CameraPitch = -(CameraPitch + (PitchRotation + math::M_DEG180));
            //}
        }
    }
   

    void GCameraComp::RotateCameraPitchAndYawFromCursor(float deltaTime, math::MVector2 MouseDelta)
    {
        CameraYaw += -MouseDelta.X * deltaTime * Sensitivity;
        CameraPitch += MouseDelta.Y * deltaTime * Sensitivity;

        UpdateCameraOrientation();
    }

    void GCameraComp::UpdateCameraOrientation()
    {
        while (CameraYaw > math::M_DEG360) CameraYaw -= math::M_DEG360;
        while (CameraYaw < 0) CameraYaw += math::M_DEG360;

        if (CameraPitch > math::M_DEG90) CameraPitch = math::M_DEG90;
        if (CameraPitch < -math::M_DEG90) CameraPitch = -math::M_DEG90;

        CameraOrientation = math::MQuaternion::Identity()
            * math::MQuaternion::FromAxisAngle(math::MVector3::UpVector(), CameraYaw)
            * math::MQuaternion::FromAxisAngle(math::MVector3::RightVector(), CameraPitch);

        math::MTransformData TransformData = GetLocalTransformData();
        TransformData.Rotation = CameraOrientation;
        SetLocalTransformData(TransformData);
    }
};
