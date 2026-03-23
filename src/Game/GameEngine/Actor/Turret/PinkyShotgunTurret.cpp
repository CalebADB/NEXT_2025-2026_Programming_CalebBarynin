#include "PinkyShotgunTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyShotgunTurret::Begin()
    {
        ATurret::Begin();

        SphereBodyMeshComp = GAMEWORLD->NewComp<GSphereMeshComp>(std::string("SphereBodyMeshComp"));
        AttachComp(this, SphereBodyMeshComp);
    }

    void APinkyShotgunTurret::Initialize()
    {
        ATurret::Initialize(ECollisionMask::Pinky, SphereShapeOffset, math::MVector3::DownVector(), 3, 10.0f, EBulletType::PinkyBlaster, 1.0f, 20.0f);

        SphereBodyMeshComp->Initialize(SphereShapeOffset, math::MVector3::GetColorPinkyBlaster(), false);
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(math::MVector3::UpVector() * SphereShapeOffset);
        SphereBodyMeshComp->SetLocalTransformData(TransformData); 
    }

    void APinkyShotgunTurret::Update(float deltaTime)
    {
        ATurret::Update(deltaTime);


    }
    void APinkyShotgunTurret::Render()
    {
        ATurret::Render();
    }
};
