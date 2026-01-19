#include "PinkyBlasterTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyBlasterTurret::Begin()
    {
        ATurret::Begin();

        SphereBodyMeshComp = GAMEWORLD->NewComp<GSphereMeshComp>(std::string("SphereBodyMeshComp"));
        AttachComp(this, SphereBodyMeshComp);
    }

    void APinkyBlasterTurret::Initialize()
    {
        ATurret::Initialize(ECollisionMask::Pinky, SphereShapeOffset, math::MVector3::UpVector(), EBulletType::PinkyBlaster, 6.0f, 20.0f);

        SphereBodyMeshComp->Initialize(SphereShapeOffset, math::MVector3::GetColorPinkyBlaster(), false);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(math::MVector3::UpVector() * SphereShapeOffset);
        SphereBodyMeshComp->SetLocalTransformData(TransformData);
        SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->PinkyBlasterTurretEntityData);

    }

    void APinkyBlasterTurret::Update(float deltaTime)
    {
        ATurret::Update(deltaTime);


    }
    void APinkyBlasterTurret::Render()
    {
        ATurret::Render();
    }
};
