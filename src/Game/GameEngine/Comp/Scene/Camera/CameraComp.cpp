#include "CameraComp.h"

namespace ge
{
    void GCameraComp::Begin()
    {
        GSceneComp::Begin();

        float MouseX = 0.0f;
        float MouseY = 0.0f;
        App::GetMousePos(MouseX, MouseY);
        LastCursorPosition = math::MVector2(MouseX, MouseY);
    }

    void GCameraComp::Update(float deltaTime)
    {
        GSceneComp::Update(deltaTime);

        HandleInput(deltaTime);
    }

    void GCameraComp::SetCameraInputType(EGameInputType GameInputType)
    {
        this->GameInputType = GameInputType;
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
   
    void GCameraComp::HandleInput(float deltaTime)
    {
        float MouseX = 0.0f;
        float MouseY = 0.0f;
        App::GetMousePos(MouseX, MouseY);
        CursorPosition = math::MVector2(MouseX, MouseY);
        CursorDelta = CursorPosition - LastCursorPosition;
        LastCursorPosition = CursorPosition;

        ControllerDelta = math::MVector2(App::GetController().GetRightThumbStickX(), App::GetController().GetRightThumbStickY());

        switch (GameInputType)
        {
        case EGameInputType::Cursor:
        {
            RotateCameraPitchAndYawFromCursor(deltaTime);
            break;
        }
        case EGameInputType::Controller:
        {
            RotateCameraPitchAndYawFromController(deltaTime);
            break;
        }
        }

        UpdateCameraOrientation();
    }

    void GCameraComp::RotateCameraPitchAndYawFromCursor(float deltaTime)
    {
        CameraYaw -= CursorDelta.X * deltaTime * CursorSensitivity;
        CameraPitch += CursorDelta.Y * deltaTime * CursorSensitivity;
    }

    void GCameraComp::RotateCameraPitchAndYawFromController(float deltaTime)
    {
        CameraYaw -= ControllerDelta.X * deltaTime * ControllerSensitivity;
        CameraPitch -= ControllerDelta.Y * deltaTime * ControllerSensitivity;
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

        if (GameCameraType == EGameCameraType::ThirdPerson)
        {
            //Do something to TransformData
        }

        TransformData.Rotation = CameraOrientation;

        SetLocalTransformData(TransformData);
    }
};
