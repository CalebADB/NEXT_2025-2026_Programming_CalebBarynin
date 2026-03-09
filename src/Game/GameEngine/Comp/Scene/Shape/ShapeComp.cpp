#include "ShapeComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void GShapeComp::Initialize(bool bIsVisible, math::MVector3 Color)
    {
        if (MeshComp != nullptr)
        {
            MeshComp->SetIsVisible(bIsVisible);
        }

        this->Color = Color;
    }

    void GShapeComp::RenderSceneData()
    {
        GSceneComp::RenderSceneData();
    }

    bool GShapeComp::GetIsVisible() const
    {
        if (MeshComp != nullptr)
        {
            return MeshComp->GetIsVisible();
        }

        return false;
    }

    math::MVector3 GShapeComp::GetColor() const
    {
        return Color;
     }

    void GShapeComp::SetIsWireframe(bool bIsWireframe)
    {
        MeshComp->SetIsWireframe(bIsWireframe);
    }

    void GSphereShapeComp::Begin()
    {
        GShapeComp::Begin();

        MeshComp = GAMEWORLD->NewComp<GSphereMeshComp>("SphereBodyMeshComp");
        AttachComp(this, MeshComp);
    }

    void GSphereShapeComp::Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        this->Radius = Radius;

        ((GSphereMeshComp*) MeshComp)->Initialize(Radius, Color, bIsOcclusionPermitted, bShouldChooseSlices, CustomLongitudeSliceCount, CustomLatitudeSliceCount);
    }

    float GSphereShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }


    void GCubeShapeComp::Begin()
    {
        GShapeComp::Begin();

        MeshComp = GAMEWORLD->NewComp<GCubeMeshComp>("CubeMeshComp");
        AttachComp(this, MeshComp);
    }

    void GCubeShapeComp::Initialize(float Length, bool bIsVisible, math::MVector3 Color, bool bIsLengthRadius)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        if (bIsLengthRadius)
        {
            this->Radius = Length;
        }
        else
        {
            this->Radius = Length * 1.414;
        }
        

        ((GCubeMeshComp*)MeshComp)->Initialize(Length, Color, bIsLengthRadius);
    }

    float GCubeShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }


    void GCylinderShapeComp::Begin()
    {
        GShapeComp::Begin();

        MeshComp = GAMEWORLD->NewComp<GCylinderMeshComp>("CylinderMeshComp");
        AttachComp(this, MeshComp);
    }

    void GCylinderShapeComp::Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        this->Radius = Radius;

        ((GCylinderMeshComp*)MeshComp)->Initialize(Radius, Color, bIsOcclusionPermitted, bShouldChooseSlices, CustomLongitudeSliceCount, CustomLatitudeSliceCount);
    }

    float GCylinderShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }


    void GConeShapeComp::Begin()
    {
        GShapeComp::Begin();

        MeshComp = GAMEWORLD->NewComp<GConeMeshComp>("ConeMeshComp");
        AttachComp(this, MeshComp);
    }

    void GConeShapeComp::Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        this->Radius = Radius;

        ((GConeMeshComp*)MeshComp)->Initialize(Radius, Color, bIsOcclusionPermitted, bShouldChooseSlices, CustomLongitudeSliceCount, CustomLatitudeSliceCount);
    }

    float GConeShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }


    void GTorusShapeComp::Begin()
    {
        GShapeComp::Begin();

        MeshComp = GAMEWORLD->NewComp<GTorusMeshComp>("TorusMeshComp");
        AttachComp(this, MeshComp);
    }

    void GTorusShapeComp::Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GShapeComp::Initialize(bIsVisible, Color);

        this->Radius = Radius;

        ((GTorusMeshComp*)MeshComp)->Initialize(Radius, Color, bIsOcclusionPermitted, bShouldChooseSlices, CustomLongitudeSliceCount, CustomLatitudeSliceCount);
    }

    float GTorusShapeComp::GetSignedDistanceFrom(math::MVector3 GlobalPosition)
    {
        return (GlobalPosition - GetGlobalTransformData().Position).GetMagnitude() - Radius;
    }
};
