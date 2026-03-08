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

    void GCameraComp::SetCameraType(EGameCameraType GameCameraType)
    {
        this->GameCameraType = GameCameraType;
    }

    void GCameraComp::SetIsSnapToTurretTrack(bool bIsSnapToTurretTrack)
    {
        this->bIsSnapToTurretTrack = bIsSnapToTurretTrack;
    }

    void GCameraComp::SetTurretTrackRenderData(math::MVector3 TurretTrackAxis, math::MVector3 TurretTrackCameraUp, math::MVector3 PlanetPosition)
    {
        this->TurretTrackAxis = TurretTrackAxis;
        this->CameraUp = TurretTrackCameraUp;
        this->PlanetPosition = PlanetPosition;
    }

    void GCameraComp::ResetTurretTrackRenderData()
    {
        this->TurretTrackAxis = math::MVector3::ForwardVector();
        this->CameraUp = DefaultCameraUp;
        this->PlanetPosition = math::MVector3::ZeroVector();
    }

    math::MTransformData GCameraComp::GetRenderCameraGlobalTransform()
    {
        if (bIsSnapToTurretTrack)
        {
            math::MTransformData TransformData = math::MTransformData::Identity();
            math::MVector3 LocalPosition = TurretTrackAxis.GetNormalized() * TurretTrackRenderDistance;
            TransformData.Position = PlanetPosition - LocalPosition;
            TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::ForwardVector(), TurretTrackAxis.GetNormalized()).GetNormalized();
            return TransformData;
        }

        return GetGlobalTransformData();
    }


    EGameCameraType GCameraComp::GetCameraType()
    {
        return GameCameraType;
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

        RotateCameraPitchAndYawFromCursor(deltaTime);
        RotateCameraPitchAndYawFromController(deltaTime);

        math::MTransformData TransformData = this->GetGlobalTransformData();

        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s GPosition: (%.2f, %.2f, %.2f)", this->GetCharName(), TransformData.Position.X, TransformData.Position.Y, TransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s GRotation: (%.2f, %.2f, %.2f)", this->GetCharName(), math::MQuaternion::ToEuler(TransformData.Rotation).X, math::MQuaternion::ToEuler(TransformData.Rotation).Y, math::MQuaternion::ToEuler(TransformData.Rotation).Z);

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

        if (CameraPitch > CameraPitchBound) CameraPitch = CameraPitchBound;
        if (CameraPitch < -CameraPitchBound) CameraPitch = -CameraPitchBound;

        CameraOrientation = math::MQuaternion::Identity()
            * math::MQuaternion::FromAxisAngle(math::MVector3::UpVector(), CameraYaw)
            * math::MQuaternion::FromAxisAngle(math::MVector3::RightVector(), CameraPitch);

        math::MTransformData TransformData = GetLocalTransformData();

        switch (GameCameraType)
        {
        case EGameCameraType::FirstPerson:
        {
            TransformData.Position = math::MVector3::ZeroVector();// (math::MVector3::BackwardVector() * FirstPersonCameraDistanceMax).GetRotatedBy(CameraOrientation);
            break;
        }
        case EGameCameraType::ThirdPerson:
        {
            TransformData.Position = (math::MVector3(0.0f, 0.1f, -1.0f).GetNormalized() * ThirdPersonCameraDistanceMax).GetRotatedBy(CameraOrientation);
            break;
        }
        }

        TransformData.Rotation = CameraOrientation;

        SetLocalTransformData(TransformData);

        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LPosition: (%.2f, %.2f, %.2f)", this->GetCharName(), TransformData.Position.X, TransformData.Position.Y, TransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LRotation: (%.2f, %.2f, %.2f)", this->GetCharName(), math::MQuaternion::ToEuler(TransformData.Rotation).X, math::MQuaternion::ToEuler(TransformData.Rotation).Y, math::MQuaternion::ToEuler(TransformData.Rotation).Z);

    }
};
