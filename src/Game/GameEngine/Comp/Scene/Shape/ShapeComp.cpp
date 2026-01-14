#include "ShapeComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void GShapeComp::Initialize(bool bIsVisible, math::MVector3 Color)
    {
        if (SphereMeshComp != nullptr)
        {
            SphereMeshComp->SetIsVisible(bIsVisible);
        }

        this->Color = Color;
    }

    void GShapeComp::RenderSceneData()
    {
        GSceneComp::RenderSceneData();
    }

    bool GShapeComp::GetIsVisible() const
    {
        if (SphereMeshComp != nullptr)
        {
            return SphereMeshComp->GetIsVisible();
        }

        return false;
    }

    math::MVector3 GShapeComp::GetColor() const
    {
        return Color;
     }


    void GSphereShapeComp::Begin()
    {
        GShapeComp::Begin();

        SphereMeshComp = GAMEWORLD->NewComp<GSphereMeshComp>("SphereMeshComp");
        AttachComp(this, SphereMeshComp);
    }

    void GSphereShapeComp::Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        this->Radius = Radius;

        SphereMeshComp->SetLocalTransformData(math::MTransformData(math::MVector3(0, 0, 0), math::MQuaternion::Identity(), math::MVector3(Radius, Radius, Radius)));
        SphereMeshComp->Initialize(Radius, Color, bIsOcclusionPermitted, bShouldChoseSlices, CustomLongitudeSliceCount, CustomLatitudeSliceCount);
    }


    float GSphereShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }
};
