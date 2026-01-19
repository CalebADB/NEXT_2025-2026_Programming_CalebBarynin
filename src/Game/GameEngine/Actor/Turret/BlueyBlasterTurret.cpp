#include "BlueyBlasterTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueyBlasterTurret::Begin()
    {
        ATurret::Begin();

        SphereBodyMeshComp = GAMEWORLD->NewComp<GSphereMeshComp>(std::string("SphereBodyMeshComp"));
        AttachComp(this, SphereBodyMeshComp);
    }

    void ABlueyBlasterTurret::Initialize()
    {
        ATurret::Initialize(ECollisionMask::Bluey, SphereShapeOffset, math::MVector3::UpVector(), EBulletType::BlueyBlaster, 100.6f, 20.0f);

        SphereBodyMeshComp->Initialize(SphereShapeOffset, math::MVector3::GetColorBlueyBlaster(), false);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(math::MVector3::UpVector() * SphereShapeOffset);
        SphereBodyMeshComp->SetLocalTransformData(TransformData);

        SetGameEntityData(GAMEWORLD->GameManagerComp->GetGameData()->BlueyBlasterTurretEntityData);
    }

    void ABlueyBlasterTurret::Update(float deltaTime)
    {
        ATurret::Update(deltaTime);


    }
    void ABlueyBlasterTurret::Render()
    {
        ATurret::Render();
    }
};
