#include "BlueyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueyBullet::Begin()
    {
        ABullet::Begin();

        CubeMeshComp = GAMEWORLD->NewComp<GCubeMeshComp>(std::string("CubeMeshComp"));
        AttachComp(this, CubeMeshComp);
    }

    void ABlueyBullet::Initialize(math::MVector3 Velocity)
    {
        ABullet::Initialize(Mass, Velocity, Size);

        CubeMeshComp->Initialize(Size, Color, false);
    }

    void ABlueyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);

        math::MTransformData TransformData = GetLocalTransformData();
        TransformData.Rotate(math::MQuaternion::FromEuler(math::MVector3::RightVector() * deltaTime));

        SetLocalTransformData(TransformData);
    }
    void ABlueyBullet::Render()
    {
        ABullet::Render();
    }
};
