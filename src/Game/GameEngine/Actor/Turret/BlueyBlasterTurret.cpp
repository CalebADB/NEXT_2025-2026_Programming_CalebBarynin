#include "BlueyBlasterTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueyBlasterTurret::Begin()
    {
        ATurret::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfHoleShapeComp"));
        AttachComp(this, SphereShapeComp);
    }

    void ABlueyBlasterTurret::Initialize()
    {
        ATurret::Initialize(math::MVector3::UpVector(), EBulletType::BlueyBlaster, 1.0f, 20.0f);


        SphereShapeComp->Initialize(SphereShapeOffset, true, math::MVector3::GetColorBlueyBlaster(), false);

        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(math::MVector3::UpVector() * SphereShapeOffset);

        SphereShapeComp->SetLocalTransformData(TransformData);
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
