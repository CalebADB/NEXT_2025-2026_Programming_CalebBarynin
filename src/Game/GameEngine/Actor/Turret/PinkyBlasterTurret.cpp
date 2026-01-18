#include "PinkyBlasterTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyBlasterTurret::Begin()
    {
        ATurret::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfHoleShapeComp"));
        AttachComp(this, SphereShapeComp);
    }

    void APinkyBlasterTurret::Initialize()
    {
        //ATurret::Initialize();


        SphereShapeComp->Initialize(SphereShapeOffset, true, math::MVector3::GetColorDarkGreen(), false);

        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Translate(math::MVector3::UpVector() * SphereShapeOffset);

        SphereShapeComp->SetLocalTransformData(TransformData);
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
