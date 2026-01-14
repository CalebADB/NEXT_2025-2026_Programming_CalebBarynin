#include "SphereMeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"
#include "GameEngine/Comp/Manager/Game/GameManager.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"


namespace ge
{
    void GSphereMeshComp::Initialize(float Radius, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices, int CustomLongitudeSliceCount, int CustomLatitudeSliceCount)
    {
        GMeshComp::SetIsOcclusionPermitted(bIsOcclusionPermitted);

        this->Radius = Radius;

        this->Color = Color;

        this->bShouldChoseSlices = bShouldChoseSlices;
        this->CustomLongitudeSliceCount = CustomLongitudeSliceCount;
        this->CustomLatitudeSliceCount = CustomLatitudeSliceCount;
        BuildGrid();
        BuildSilouetteTree();
    }

    void GSphereMeshComp::RenderSceneData()
    {
        GMeshComp::RenderSceneData();
    }

    void GSphereMeshComp::BuildRenderDataBuffer()
    {
        GMeshComp::BuildRenderDataBuffer();

        if (!bIsVisible)
        {
            return;
        }

        MinScreenXDotProductLimit = -10.0f;
        MaxScreenXDotProductLimit = -10.0f;
        MinScreenYDotProductLimit = -10.0f;
        MaxScreenYDotProductLimit = -10.0f;
        MaxScreenRadius = 0.0f;

        BuildSphereRenderDataBuffer();
    }

    void GSphereMeshComp::BuildGrid()
    {
        RadialGrid.clear();

        if (bShouldChoseSlices)
        {
            LongitudeSliceCount = CustomLongitudeSliceCount;
            LatitudeSliceCount = CustomLatitudeSliceCount;
        }
        else
        {
            LongitudeSliceCount = (int)std::fmaxf(MinLongitudeSliceCount, (Radius * MinLongitudeSliceCount));
            LatitudeSliceCount = (int)std::fmaxf(MinLatitudeSliceCount, (Radius * MinLatitudeSliceCount));;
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

    void GSphereMeshComp::BuildSilouetteTree()
    {

        for (int Idx = 0; Idx < 4; Idx++)
        {
            FSilouetteNode SilouetteNodeFirstDegree;
            SilouetteNodeFirstDegree.bIsTriangle = true;

            for (int Idx = 0; Idx < 1; Idx++)
            {
                FSilouetteNode SilouetteNodeSecondDegree;
                SilouetteNodeSecondDegree.bIsTriangle = true;

                for (int Idx = 0; Idx < 2; Idx++)
                {
                    FSilouetteNode SilouetteNodeThirdDegree;
                    SilouetteNodeThirdDegree.bIsTriangle = true;

                    SilouetteNodeSecondDegree.Nodes.push_back(SilouetteNodeThirdDegree);
                }
                SilouetteNodeFirstDegree.Nodes.push_back(SilouetteNodeSecondDegree);
            }
            SilouetteNodeTree.Nodes.push_back(SilouetteNodeFirstDegree);
        }
    }


    void GSphereMeshComp::BuildSphereRenderDataBuffer()
    {
        DisplacementGrid.clear();
        DotProductGrid.clear();

        math::MVector3 SphereCenter = GetGlobalTransformData().Position;
        math::MQuaternion SphereRotation = GetGlobalTransformData().Rotation;
        math::MVector3 Scale = GetGlobalTransformData().Scale;

        math::MVector3 PlayerPosition = GAMEWORLD->GameManagerComp->GetPlayer()->GetGlobalTransformData().Position;

        math::MVector3 RotatedNorthPole = LocalNorthPole.GetRotatedBy(SphereRotation) * Radius;//math::MVector3(LocalNorthPole.X * Scale.X, LocalNorthPole.Y * Scale.Y, LocalNorthPole.Z * Scale.Z).RotatedBy(SphereRotation);
        math::MVector3 RotatedSouthPole = math::MVector3::GetInverse(RotatedNorthPole);

        math::MVector3 SphereToPlayer = PlayerPosition - SphereCenter;
        math::MVector3 SphereToPlayerDir = (SphereToPlayer).GetNormalized();

        float GlobalNorthPoleDotProduct = math::MVector3::CalcDotProduct(RotatedNorthPole, SphereToPlayerDir);
        float GlobalSouthPoleDotProduct = math::MVector3::CalcDotProduct(RotatedSouthPole, SphereToPlayerDir);

        {
            if (App::IsKeyPressed(App::KEY_G)) // G Key
            {
                bIsSilouetteFrozen = true;
            }
            if (App::IsKeyPressed(App::KEY_H)) // H Key
            {
                bIsSilouetteFrozen = false;
            }

            if (!bIsSilouetteFrozen)
            {
                SilouetteSphereToPlayer = SphereToPlayer;
                SilouetteSphereToPlayerDir = SphereToPlayerDir;
            }
            else
            {
                int debug = 20 + 30;
            }

            float SphereToPlayerDistance = SilouetteSphereToPlayer.GetMagnitude();
            float SilouetteEdgeRotationAngle = acosf(Radius / SphereToPlayerDistance);
            debug::Output(debug::EOutputType::Always, "SilouetteEdgeRotationAngle: %.2f, Radius: %.2f, SphereToPlayerDistance: %.2f", (SilouetteEdgeRotationAngle / math::M_DEG_TO_RAD), Radius, SphereToPlayerDistance);
            math::MVector3 ArbitraryVector = math::MVector3::ForwardVector();
            if (SphereToPlayer.X <= SphereToPlayer.Y 
                && 
                SphereToPlayer.X <= SphereToPlayer.Z)
            {
                ArbitraryVector = math::MVector3::ForwardVector();
            }
            else if (SphereToPlayer.Y <= SphereToPlayer.Z)
            {
                ArbitraryVector = math::MVector3::UpVector();
            }

            math::MVector3 SilouetteEdgeRotationAxis = SilouetteSphereToPlayerDir.GetCrossProduct(ArbitraryVector).GetNormalized();
            

            math::MQuaternion SilouetteEdgeRotation = math::MQuaternion::FromAxisAngle(SilouetteEdgeRotationAxis, SilouetteEdgeRotationAngle);

            math::MVector3 SilouetteCoordBase = SilouetteSphereToPlayerDir * (Radius);
            math::MVector3 SilouetteCoordFirstDegreeA = SilouetteCoordBase.GetRotatedBy(SilouetteEdgeRotation);


            //for (int Idx = 0; Idx < 60; Idx++)
            //{
            //    math::MVector3 SilouetteEdgePrev = SilouetteEdge;
            //    SilouetteEdge = SilouetteEdge.GetRotatedBy(SilouetteCircumferenceRotation);

            //    BuildSphereLineRenderDataBuffer(
            //        SphereCenter ,
            //        SphereCenter + SilouetteEdge,
            //        1.0f,
            //        true);
            //}
            math::MQuaternion FirstDegreeRotation = math::MQuaternion::FromAxisAngle(SilouetteSphereToPlayerDir, math::M_DEG90);
            math::MQuaternion SecondDegreeRotation = math::MQuaternion::FromAxisAngle(SilouetteSphereToPlayerDir, math::M_DEG45);
            math::MQuaternion ThirdDegreeRotation = math::MQuaternion::FromAxisAngle(SilouetteSphereToPlayerDir, math::M_DEG45 / 2.0f);
            for (int Idx1 = 0; Idx1 < 4; Idx1++)
            {
                math::MVector3 SilouetteCoordFirstDegreeB = SilouetteCoordFirstDegreeA.GetRotatedBy(FirstDegreeRotation);
                for (int Idx2 = 0; Idx2 < 1; Idx2++)
                {
                    math::MVector3 SilouetteCoordSecondDegreeA = SilouetteCoordFirstDegreeA.GetRotatedBy(SecondDegreeRotation);

                    SilouetteNodeTree.Nodes[Idx1].Nodes[Idx2].TrianglePointA = SphereCenter + SilouetteCoordFirstDegreeA;
                    SilouetteNodeTree.Nodes[Idx1].Nodes[Idx2].TrianglePointB = SphereCenter + SilouetteCoordFirstDegreeB;
                    SilouetteNodeTree.Nodes[Idx1].Nodes[Idx2].TrianglePointC = SphereCenter + SilouetteCoordSecondDegreeA;

                    SilouetteNodeTree.Nodes[Idx1].Nodes[Idx2].SetTriangleScreenPoints();
                    SilouetteNodeTree.Nodes[Idx1].Nodes[Idx2].SetBoundsFromTriangle();
                }

                SilouetteNodeTree.Nodes[Idx1].TrianglePointA = SphereCenter + SilouetteCoordFirstDegreeA;
                SilouetteNodeTree.Nodes[Idx1].TrianglePointB = SphereCenter + SilouetteCoordFirstDegreeB;
                SilouetteNodeTree.Nodes[Idx1].TrianglePointC = SphereCenter;

                SilouetteNodeTree.Nodes[Idx1].SetTriangleScreenPoints();
                SilouetteNodeTree.Nodes[Idx1].SetBoundsFromTriangle();

                SilouetteCoordFirstDegreeA = SilouetteCoordFirstDegreeB;
            }
            
            //std::vector<math::MVector3> SilouetteTriangle;

            //SilouetteTriangles.push_back(SilouetteTriangle);
        }


        DisplacementGrid.resize(LongitudeSliceCount);
        DotProductGrid.resize(LongitudeSliceCount);
        for (int StrandIdx = 0; StrandIdx < LongitudeSliceCount; StrandIdx++)
        {
            DisplacementGrid[StrandIdx].reserve(LatitudeSliceCount);
            DotProductGrid[StrandIdx].reserve(LatitudeSliceCount);

            for (int DegreeIdx = 0; DegreeIdx < LatitudeSliceCount; DegreeIdx++)
            {
                // Compute the global direction of this lat-lon
                math::MVector3 SphereCoord = LocalNorthPole.GetRotatedBy(RadialGrid[StrandIdx][DegreeIdx]).GetRotatedBy(SphereRotation) * Radius;

                // Dot with the sphere->player direction
                float DotProduct = -math::MVector3::CalcDotProduct(SphereCoord - SphereToPlayer, SphereCoord);

                DisplacementGrid[StrandIdx].push_back(SphereCoord);
                DotProductGrid[StrandIdx].push_back(DotProduct);
            }
        }

        math::MVector3 GlobalNorthPole = SphereCenter + RotatedNorthPole;
        math::MVector3 GlobalSouthPole = SphereCenter + RotatedSouthPole;

        math::MMatrix4x4 ViewMatrix = GAMEWORLD->RenderManagerComp->GetViewMatrix();
        math::MMatrix4x4 ProjectionMatrix = GAMEWORLD->RenderManagerComp->GetProjectionMatrix();

        math::MVector3 SphereCenterDebug = SphereCenter;

        SphereCenterDebug.TransformPosition(ViewMatrix);
        SphereCenterDebug.TransformPosition(ProjectionMatrix);
        SphereZValue = SphereCenterDebug.Z;
        SphereCenterDebug.X /= SphereZValue;
        SphereCenterDebug.Y /= SphereZValue;

        float Vertex1ScreenX = (SphereCenterDebug.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
        float Vertex1ScreenY = (1 - SphereCenterDebug.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
        ScreenMin.X = Vertex1ScreenX;
        ScreenMin.Y = Vertex1ScreenY;
        ScreenMax.X = Vertex1ScreenX;
        ScreenMax.Y = Vertex1ScreenY;

        ScreenSphereCenter.X = Vertex1ScreenX;
        ScreenSphereCenter.Y = Vertex1ScreenY;
        ScreenSphereCenter.Z = SphereZValue;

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
                BuildSphereLineRenderDataBuffer(
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx], 
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx + 1],
                    (DotProductGrid[StrandIdx][DegreeIdx] + DotProductGrid[StrandIdx][DegreeIdx + 1]) / 2.0f,
                    false
                    );
                BuildSphereLineRenderDataBuffer(
                    SphereCenter + DisplacementGrid[StrandIdx][DegreeIdx], 
                    SphereCenter + DisplacementGrid[(StrandIdx + 1) % LongitudeSliceCount][DegreeIdx],
                    (DotProductGrid[StrandIdx][DegreeIdx] + DotProductGrid[StrandIdx][DegreeIdx + 1]) / 2.0f,
                    false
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


        RenderDataLines.push_back(FRenderDataLine(
            math::MVector3(ScreenMin.X, ScreenMin.Y, 0.0f),
            math::MVector3(ScreenMin.X, ScreenMax.Y, 0.0f),
            math::MVector3::GetColorRed()));

        RenderDataLines.push_back(FRenderDataLine(
            math::MVector3(ScreenMin.X, ScreenMax.Y, 0.0f),
            math::MVector3(ScreenMax.X, ScreenMax.Y, 0.0f),
            math::MVector3::GetColorRed()));

        RenderDataLines.push_back(FRenderDataLine(
            math::MVector3(ScreenMax.X, ScreenMin.Y, 0.0f),
            math::MVector3(ScreenMax.X, ScreenMax.Y, 0.0f),
            math::MVector3::GetColorRed()));

        RenderDataLines.push_back(FRenderDataLine(
            math::MVector3(ScreenMin.X, ScreenMin.Y, 0.0f),
            math::MVector3(ScreenMax.X, ScreenMin.Y, 0.0f),
            math::MVector3::GetColorRed()));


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
}
