#include "SphereMeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void GSphereMeshComp::Initialize(float Radius, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        this->Radius = Radius;

        this->Color = Color;

        this->bShouldChooseSlices = bShouldChooseSlices;
        this->CustomLongitudeSliceCount = CustomLongitudeSliceCount;
        this->CustomLatitudeSliceCount = CustomLatitudeSliceCount;
        BuildRadialGrid();
        //BuildSilhouetteTree();
    }

    void GSphereMeshComp::Destroy()
    {
        FreeFrameRenderData();


        GMeshComp::Destroy();
    }

    void GSphereMeshComp::RenderSceneData()
    {
        GMeshComp::RenderSceneData();
    }

    void GSphereMeshComp::BuildRenderDataBuffer()
    {
        GMeshComp::BuildRenderDataBuffer();

        for (int StrandIdx = 0; StrandIdx < DisplacementGrid.size(); StrandIdx++)
        {
            DisplacementGrid[StrandIdx].clear();
        }
        for (int StrandIdx = 0; StrandIdx < DotProductGrid.size(); StrandIdx++)
        {
            DotProductGrid[StrandIdx].clear();
        }

        if (!bIsVisible)
        {
            return;
        }

        MinScreenXDotProductLimit = -10.0f;
        MaxScreenXDotProductLimit = -10.0f;
        MinScreenYDotProductLimit = -10.0f;
        MaxScreenYDotProductLimit = -10.0f;
        MaxScreenRadius = 0.0f;

        BuildGridRenderDataBuffer();
    }

    void GSphereMeshComp::BuildRadialGrid()
    {
        RadialGrid.clear();

        if (bShouldChooseSlices)
        {
            LongitudeSliceCount = CustomLongitudeSliceCount;
            LatitudeSliceCount = CustomLatitudeSliceCount;
        }
        else
        {
            LongitudeSliceCount = (int)std::fmaxf(MinLongitudeSliceCount, (Radius * MinLongitudeSliceCount / 2));
            LatitudeSliceCount = (int)std::fmaxf(MinLatitudeSliceCount, (Radius * MinLatitudeSliceCount / 2));;
        }
        math::MQuaternion LongitudeSliceDisplacement = math::MQuaternion::FromEuler(math::MVector3(0, 2 * math::M_PI / LongitudeSliceCount, 0));
        math::MQuaternion LatitudeSliceDisplacement = math::MQuaternion::FromEuler(math::MVector3(math::M_PI / (LatitudeSliceCount + 1), 0, 0));
        RadialGrid.resize(LongitudeSliceCount);

        math::MQuaternion LongitudeCoord = math::MQuaternion::Identity();
        for (int StrandIdx = 0; StrandIdx < LongitudeSliceCount; StrandIdx++)
        {
            RadialGrid[StrandIdx].reserve(LatitudeSliceCount);

            math::MQuaternion RadialCoord = LongitudeCoord;

            for (int LatitudeSliceIdx = 0; LatitudeSliceIdx < LatitudeSliceCount; LatitudeSliceIdx++)
            {
                RadialCoord = RadialCoord * LatitudeSliceDisplacement;
                RadialGrid[StrandIdx].push_back(RadialCoord);
            }

            LongitudeCoord = LongitudeCoord * LongitudeSliceDisplacement;
        }
    }

    void GSphereMeshComp::BuildSilhouetteTree()
    {

        for (int Idx = 0; Idx < 4; Idx++)
        {
            FSilhouetteNode SilhouetteNodeFirstDegree;
            SilhouetteNodeFirstDegree.bIsTriangle = true;

            for (int Idx = 0; Idx < 1; Idx++)
            {
                FSilhouetteNode SilhouetteNodeSecondDegree;
                SilhouetteNodeSecondDegree.bIsTriangle = true;

                for (int Idx = 0; Idx < 2; Idx++)
                {
                    FSilhouetteNode SilhouetteNodeThirdDegree;
                    SilhouetteNodeThirdDegree.bIsTriangle = true;

                    SilhouetteNodeSecondDegree.Nodes.push_back(SilhouetteNodeThirdDegree);
                }
                SilhouetteNodeFirstDegree.Nodes.push_back(SilhouetteNodeSecondDegree);
            }
            SilhouetteNodeTree.Nodes.push_back(SilhouetteNodeFirstDegree);
        }
    }


    void GSphereMeshComp::BuildGridRenderDataBuffer()
    {
        if (DisplacementGrid.size() != LongitudeSliceCount || DisplacementGrid[0].size() != LatitudeSliceCount) 
        {
            DisplacementGrid.resize(LongitudeSliceCount);
            DotProductGrid.resize(LongitudeSliceCount);
        }

        math::MVector3 SphereCenter = GetGlobalTransformData().Position;
        math::MQuaternion SphereRotation = GetGlobalTransformData().Rotation;
        math::MVector3 Scale = GetGlobalTransformData().Scale;


        AActor* DebugPlayer = GAMEWORLD->GameManagerComp->GetPlayer();
        if (DebugPlayer == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "DebugPlayer is nullptr");
        }

        GCameraComp* DebugCameraComp = GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera();
        if (DebugCameraComp == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "DebugCameraComp is nullptr");
        }

        math::MTransformData TransformData = GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->GetRenderCameraGlobalTransform();


        math::MVector3 CameraPosition = GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->GetRenderCameraGlobalTransform().Position;
        math::MVector3 RotatedLocalNorthPole = LocalNorthPole.GetRotatedBy(SphereRotation) * Radius;//math::MVector3(LocalNorthPole.X * Scale.X, LocalNorthPole.Y * Scale.Y, LocalNorthPole.Z * Scale.Z).RotatedBy(SphereRotation);
        math::MVector3 RotatedLocalSouthPole = math::MVector3::GetInverse(RotatedLocalNorthPole);

        math::MVector3 SphereToCamera = CameraPosition - SphereCenter;
        math::MVector3 SphereToCameraDir = math::MVector3::ForwardVector();
        if (math::MVector3::IsZeroVector(SphereToCamera))
        {
            SphereToCameraDir = SphereToCameraDir.GetRotatedBy(GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->GetRenderCameraGlobalTransform().Rotation);
        }
        else
        {
            SphereToCameraDir = (SphereToCamera).GetNormalized();
        }
         

        float GlobalNorthPoleDotProduct = math::MVector3::CalcDotProduct(RotatedLocalNorthPole, SphereToCameraDir);
        float GlobalSouthPoleDotProduct = math::MVector3::CalcDotProduct(RotatedLocalSouthPole, SphereToCameraDir);

        for (int StrandIdx = 0; StrandIdx < LongitudeSliceCount; StrandIdx++)
        {
            for (int DegreeIdx = 0; DegreeIdx < LatitudeSliceCount; DegreeIdx++)
            {
                // Compute the global direction of this lat-lon
                math::MVector3 SphereCoord = LocalNorthPole.GetRotatedBy(RadialGrid[StrandIdx][DegreeIdx]).GetStretchedBy(Scale).GetRotatedBy(SphereRotation) * Radius;

                // Dot with the sphere->camera direction
                float DotProduct = -math::MVector3::CalcDotProduct(SphereCoord - SphereToCamera, SphereCoord);

                DisplacementGrid[StrandIdx].push_back(SphereCoord);
                DotProductGrid[StrandIdx].push_back(DotProduct);
            }
        }

        math::MVector3 GlobalNorthPole = SphereCenter + RotatedLocalNorthPole;
        math::MVector3 GlobalSouthPole = SphereCenter + RotatedLocalSouthPole;

        math::MMatrix4x4 ViewMatrix = GAMEWORLD->RenderManagerComp->GetViewMatrix();
        math::MMatrix4x4 ProjectionMatrix = GAMEWORLD->RenderManagerComp->GetProjectionMatrix();


        for (int StrandIdx = 0; StrandIdx < LongitudeSliceCount; StrandIdx++)
        {
            math::MVector3 LineColor = Color;

            BuildSphereLineRenderDataBuffer(
                GlobalNorthPole,
                SphereCenter + DisplacementGrid[StrandIdx][0],
                (GlobalNorthPoleDotProduct + DotProductGrid[StrandIdx][0]) / 2.0f,
                true
            );

            for (int DegreeIdx = 0; DegreeIdx < LatitudeSliceCount - 1; DegreeIdx++)
            {
                BuildSphereTriRenderDataBuffer(
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx],
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx + 1],
                    SphereCenter + DisplacementGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx],
                    (DotProductGrid[StrandIdx][DegreeIdx] 
                    + DotProductGrid[StrandIdx][DegreeIdx + 1]
                    + DotProductGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx]) / 3.0f
                );
                BuildSphereTriRenderDataBuffer(
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx + 1],
                    SphereCenter + DisplacementGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx],
                    SphereCenter + DisplacementGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx + 1],
                    (DotProductGrid[StrandIdx][DegreeIdx + 1]
                    + DotProductGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx]
                    + DotProductGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx + 1]) / 3.0f
                );
            }

            BuildSphereLineRenderDataBuffer(
                SphereCenter + DisplacementGrid[StrandIdx][LatitudeSliceCount - 1],
                SphereCenter + DisplacementGrid[(StrandIdx + 1) % LongitudeSliceCount][LatitudeSliceCount - 1],
                (DotProductGrid[StrandIdx][LatitudeSliceCount - 1] + DotProductGrid[(StrandIdx + 1) % LongitudeSliceCount][LatitudeSliceCount - 1]) / 2.0f,
                false
            );
            BuildSphereLineRenderDataBuffer(
                SphereCenter + DisplacementGrid[StrandIdx][LatitudeSliceCount - 1],
                GlobalSouthPole,
                (DotProductGrid[StrandIdx][LatitudeSliceCount - 1] + GlobalSouthPoleDotProduct) / 2.0f,
                true
            );
        }
    }

    void GSphereMeshComp::BuildSphereLineRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, float DotProduct, bool bIsPole)
    {
        if (DotProduct < 0.0f)
        {
            return;
        }

        math::MVector3 LineColor = Color;
        DotProduct /= 2;
        if (DotProduct < 1.0f)
        {
            LineColor = math::MVector3(DotProduct * LineColor.X, DotProduct * LineColor.Y, DotProduct * LineColor.Z);
        }

        math::MMatrix4x4 ViewMatrix = GAMEWORLD->RenderManagerComp->GetViewMatrix();
        math::MMatrix4x4 ProjectionMatrix = GAMEWORLD->RenderManagerComp->GetProjectionMatrix();

        Vertex1.TransformPosition(ViewMatrix);
        Vertex2.TransformPosition(ViewMatrix);
        Vertex1.TransformPosition(ProjectionMatrix);
        Vertex2.TransformPosition(ProjectionMatrix);

        if (Vertex1.Z >= 0.0f
            ||
            Vertex2.Z >= 0.0f
            )
        {
            return;
        }

        Vertex1.X /= Vertex1.Z;
        Vertex1.Y /= Vertex1.Z;
        Vertex2.X /= Vertex2.Z;
        Vertex2.Y /= Vertex2.Z;

        float Vertex1ScreenX = (Vertex1.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex1ScreenY = (1 - Vertex1.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
        float Vertex2ScreenX = (Vertex2.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex2ScreenY = (1 - Vertex2.Y) * APP_VIRTUAL_HEIGHT * 0.5f;


        bool bIsNewLimit = false;
        if (Vertex1ScreenX < ScreenMin.X) 
        { 
            ScreenMin.X = Vertex1ScreenX; 
            MinScreenXDotProductLimit = DotProduct; 
            bIsNewLimit = true;
        }
        else if (ScreenMax.X < Vertex1ScreenX) 
        { 
            ScreenMax.X = Vertex1ScreenX; 
            MaxScreenXDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }
        if (Vertex1ScreenY < ScreenMin.Y) 
        { 
            ScreenMin.Y = Vertex1ScreenY; 
            MinScreenYDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }
        else if (ScreenMax.Y < Vertex1ScreenY) 
        { 
            ScreenMax.Y = Vertex1ScreenY; 
            MaxScreenYDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }

        if (Vertex2ScreenX < ScreenMin.X) 
        { 
            ScreenMin.X = Vertex2ScreenX; 
            MinScreenXDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }
        else if (ScreenMax.X < Vertex2ScreenX) 
        { 
            ScreenMax.X = Vertex2ScreenX; 
            MaxScreenXDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }
        if (Vertex2ScreenY < ScreenMin.Y) 
        { 
            ScreenMin.Y = Vertex2ScreenY; 
            MinScreenYDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }
        else if (ScreenMax.Y < Vertex2ScreenY) 
        { 
            ScreenMax.Y = Vertex2ScreenY; 
            MaxScreenYDotProductLimit = DotProduct;
            bIsNewLimit = true;
        }

        if (bIsNewLimit
            &&
            !bIsPole)
        {
            float XDiff = Vertex1ScreenX - ScreenSphereCenter.X;
            float YDiff = Vertex1ScreenY - ScreenSphereCenter.Y;

            float ScreenRadius = std::sqrt((XDiff * XDiff) + (YDiff * YDiff));
            if (ScreenRadius > MaxScreenRadius)
            {
                MaxScreenRadius = ScreenRadius;
            }
        }
//        if (!bIsPole) return;
        RenderDataLines.push_back(FRenderDataLine(
            math::MVector3(Vertex1ScreenX, Vertex1ScreenY, 0.0f),
            math::MVector3(Vertex2ScreenX, Vertex2ScreenY, 0.0f),
            bIsPole ? math::MVector3::GetColorMagenta() : LineColor));
    }
    void GSphereMeshComp::BuildSphereTriRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, math::MVector3 Vertex3, float DotProduct)
    {
        if (DotProduct < 0.0f)
        {
            return;
        }

        math::MMatrix4x4 ViewMatrix = GAMEWORLD->RenderManagerComp->GetViewMatrix();
        math::MMatrix4x4 ProjectionMatrix = GAMEWORLD->RenderManagerComp->GetProjectionMatrix();

        Vertex1.TransformPosition(ViewMatrix);
        Vertex2.TransformPosition(ViewMatrix);
        Vertex3.TransformPosition(ViewMatrix);
        Vertex1.TransformPosition(ProjectionMatrix);
        Vertex2.TransformPosition(ProjectionMatrix);
        Vertex3.TransformPosition(ProjectionMatrix);

        if (Vertex1.Z >= 0.0f
            ||
            Vertex2.Z >= 0.0f
            ||
            Vertex3.Z >= 0.0f
            )
        {
            return;
        }

        Vertex1.X /= Vertex1.Z;
        Vertex1.Y /= Vertex1.Z;
        Vertex2.X /= Vertex2.Z;
        Vertex2.Y /= Vertex2.Z;
        Vertex3.X /= Vertex3.Z;
        Vertex3.Y /= Vertex3.Z;

        float Vertex1ScreenX = (Vertex1.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex1ScreenY = (1 - Vertex1.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
        float Vertex2ScreenX = (Vertex2.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex2ScreenY = (1 - Vertex2.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
        float Vertex3ScreenX = (Vertex3.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex3ScreenY = (1 - Vertex3.Y) * APP_VIRTUAL_HEIGHT * 0.5f;

        RenderDataTris.push_back(FRenderDataTri(
            FRenderDataVertex(math::MVector3(Vertex1ScreenX, Vertex1ScreenY, Vertex1.Z / ZCameraShrink), 1.0f, Color),
            FRenderDataVertex(math::MVector3(Vertex2ScreenX, Vertex2ScreenY, Vertex2.Z / ZCameraShrink), 1.0f, Color),
            FRenderDataVertex(math::MVector3(Vertex3ScreenX, Vertex3ScreenY, Vertex3.Z / ZCameraShrink), 1.0f, Color)
            ));
    }

    void GSphereMeshComp::FreeFrameRenderData()
    {
        for (int StrandIdx = 0; StrandIdx < RadialGrid.size(); StrandIdx++)
        {
            RadialGrid[StrandIdx].clear();
            RadialGrid[StrandIdx].shrink_to_fit();
        }
        RadialGrid.clear();
        RadialGrid.shrink_to_fit();

        for (int StrandIdx = 0; StrandIdx < DisplacementGrid.size(); StrandIdx++)
        {
            DisplacementGrid[StrandIdx].clear();
            DisplacementGrid[StrandIdx].shrink_to_fit();
        }
        DisplacementGrid.clear();
        DisplacementGrid.shrink_to_fit();

        for (int StrandIdx = 0; StrandIdx < DotProductGrid.size(); StrandIdx++)
        {
            DotProductGrid[StrandIdx].clear();
            DotProductGrid[StrandIdx].shrink_to_fit();
        }
        DotProductGrid.clear();
        DotProductGrid.shrink_to_fit();

    }
}
