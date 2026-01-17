#include "DebugProp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ADebugProp::Begin()
    {
        AProp::Begin();

        BodyComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("BodyComp"));
        AttachComp(PhysicalComp, BodyComp);
        PhysicalComp->AddShape(BodyComp);

        HeadComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("HeadComp"));
        AttachComp(PhysicalComp, HeadComp);

        ArmComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("ArmComp"));
        AttachComp(PhysicalComp, ArmComp);
    }
    void ADebugProp::Initialize()
    {
        float Mass = 1.0f; 
        math::MVector3 Velocity = math::MVector3(0, 0, 0.0f);
        float Radius = 0.5f;
        math::MVector3 HeadDisplacement = math::MVector3(0.0f, 5.0f, 0);
        math::MVector3 ArmDisplacement = math::MVector3(5.0f, 0, 0);
        math::MVector3 RelatedPropDisplacement = math::MVector3(5.0f, 5.0f, 0);

        AProp::Initialize(Mass, Velocity, Radius);

        BodyComp->Initialize(Radius, true, math::MVector3::GetColorGreen(), false);
        HeadComp->Initialize(Radius, false, math::MVector3::GetColorDarkGreen(), false);
        ArmComp->Initialize(Radius, false, math::MVector3::GetColorDarkGreen(), false);

        math::MTransformData HeadTransformData = math::MTransformData::Identity();
        HeadTransformData.Position = HeadDisplacement;
        HeadComp->SetLocalTransformData(HeadTransformData);

        math::MTransformData ArmTransformData = math::MTransformData::Identity();
        ArmTransformData.Position = ArmDisplacement;
        ArmComp->SetLocalTransformData(ArmTransformData);

        ATimeContainerProp* RelatedProp = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("RelatedProp"), this, RelatedPropDisplacement, math::MQuaternion::Identity());
        RelatedProp->Initialize(2.222f, math::MVector3(0, 0, 0), 2, math::MVector3::GetColorRed());
    }

    void ADebugProp::Update(float deltaTime)
    {
        AProp::Update(deltaTime);

        //math::MTransformData TransformData = this->GetLocalTransformData();
        //TransformData.Rotate(math::MQuaternion::FromEuler(math::MVector3(0.0f, RotationSpeed * deltaTime, 0.0f)));
        //this->SetLocalTransformData(TransformData);

        math::MTransformData HeadTransformData = HeadComp->GetLocalTransformData();
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LPosition: (%.2f, %.2f, %.2f)", HeadComp->GetCharName(), HeadTransformData.Position.X, HeadTransformData.Position.Y, HeadTransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LRotation: (%.2f, %.2f, %.2f)", HeadComp->GetCharName(), math::MQuaternion::ToEuler(HeadTransformData.Rotation).X, math::MQuaternion::ToEuler(HeadTransformData.Rotation).Y, math::MQuaternion::ToEuler(HeadTransformData.Rotation).Z);

        math::MTransformData ArmTransformData = ArmComp->GetLocalTransformData();
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LPosition: (%.2f, %.2f, %.2f)", HeadComp->GetCharName(), ArmTransformData.Position.X, ArmTransformData.Position.Y, ArmTransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LRotation: (%.2f, %.2f, %.2f)", HeadComp->GetCharName(), math::MQuaternion::ToEuler(ArmTransformData.Rotation).X, math::MQuaternion::ToEuler(ArmTransformData.Rotation).Y, math::MQuaternion::ToEuler(ArmTransformData.Rotation).Z);
    }

    void ADebugProp::Render()
    {
        AProp::Render();
    }

};
