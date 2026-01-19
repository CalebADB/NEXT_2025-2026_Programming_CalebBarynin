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
        ABullet::Initialize(ECollisionMask::Bluey, Mass, Velocity, Size);

        CubeMeshComp->Initialize(Size * 2.0f, math::MVector3::GetColorBlueyBullet(), true);
        SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyBlasterBulletEntityData);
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
