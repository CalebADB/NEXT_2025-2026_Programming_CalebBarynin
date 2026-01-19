#include "PinkyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyBullet::Begin()
    {
        ABullet::Begin();

        CubeMeshComp = GAMEWORLD->NewComp<GCubeMeshComp>(std::string("CubeMeshComp"));
        AttachComp(this, CubeMeshComp);
    }

    void APinkyBullet::Initialize(math::MVector3 Velocity)
    {
        ABullet::Initialize(ECollisionMask::Pinky, Mass, Velocity, Size);

        CubeMeshComp->Initialize(Size * 2.0f, math::MVector3::GetColorPinkyBullet(), true);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::UpVector(), math::MVector3::OneVector()).GetNormalized();
        CubeMeshComp->SetLocalTransformData(TransformData);
    }

    void APinkyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);

        math::MTransformData TransformData = GetLocalTransformData();
        TransformData.Rotate(math::MQuaternion::FromEuler(math::MVector3::RightVector() * deltaTime));

        SetLocalTransformData(TransformData);
    }
    void APinkyBullet::Render()
    {
        ABullet::Render();
    }
};
