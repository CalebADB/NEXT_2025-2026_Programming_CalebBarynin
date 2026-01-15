#include "RenderManager.h"

namespace ge
{
    void GRenderManagerComp::Begin()
    {
        GManagerComp::Begin();
    }

    void GRenderManagerComp::AssignGameCamera(GCameraComp* CameraComp)
    {
        this->GameCameraComp = CameraComp;
    }

    void GRenderManagerComp::AddMeshComp(GMeshComp* MeshComp)
    {
        MeshComps.push_back(MeshComp);
    }

    void GRenderManagerComp::RemoveMeshComp(GMeshComp* MeshComp)
    {
        // Iterator for the vector
        auto MeshCompIter = MeshComps.begin();

        // Iterate through the vector
        while (MeshCompIter != MeshComps.end())
        {
            if (*MeshCompIter == MeshComp)
            {
                MeshComps.erase(MeshCompIter);
                return;
            }
            MeshCompIter++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PhysicalComp_%s was not in PhysicalComps", MeshComp->GetCharName());
    }

    void GRenderManagerComp::Update(float deltaTime)
    {
        GComp::Update(deltaTime);
    }

    void GRenderManagerComp::BuildMatrices()
    {
        // Preliminary checks
        if (GameCameraComp == nullptr)
        {
            return;
        }

        debug::Output(debug::Always, "BuildMatrices");

        // Get camera orientation and position
        math::MQuaternion CamOrientation = GameCameraComp->GetGlobalTransformData().Rotation;
        math::MVector3 CamPosition = GameCameraComp->GetGlobalTransformData().Position; // Ensure this method exists in GSceneComp or GCameraComp

        // Define camera's target based on orientation
        math::MVector3 CamDirection = math::MVector3::ForwardVector().GetRotatedBy(CamOrientation); // Assuming ForwardVector gives the forward direction in world space
        math::MVector3 CamTarget = CamPosition + CamDirection;

        math::MVector3 CamUp = math::MVector3::UpVector().GetRotatedBy(CamOrientation);
        // Compute view matrix
        ViewMatrix = math::MMatrix4x4::CreateViewMatrix(CamPosition, CamTarget, CamUp);
        
        ProjectionMatrix = BuildProjectionMatrix();
    }

    void GRenderManagerComp::PostProcess()
    {
        for (GMeshComp* MeshComp : MeshComps)
        {
            if (MeshComp->GetIsOcclusionPermitted())
            {
                AddOccludedMeshData(MeshComp);
                continue;
            }

            std::vector<FRenderDataLine> RenderDataLines = MeshComp->GetRenderDataLines();

            for (int LineIdx = 0; LineIdx < RenderDataLines.size(); LineIdx++)
            {
                App::DrawLine(
                    RenderDataLines[LineIdx].Point1.X,
                    RenderDataLines[LineIdx].Point1.Y,
                    RenderDataLines[LineIdx].Point2.X,
                    RenderDataLines[LineIdx].Point2.Y,
                    RenderDataLines[LineIdx].Color.X,
                    RenderDataLines[LineIdx].Color.Y,
                    RenderDataLines[LineIdx].Color.Z);

            }

            std::vector<FRenderDataTri> RenderDataTris = MeshComp->GetRenderDataTris();

            for (int TriIdx = 0; TriIdx < RenderDataTris.size(); TriIdx++)
            {
                App::DrawTriangle(
                    RenderDataTris[TriIdx].Vertex1.Point.X, RenderDataTris[TriIdx].Vertex1.Point.Y, RenderDataTris[TriIdx].Vertex1.Point.Z, RenderDataTris[TriIdx].Vertex1.W,
                    RenderDataTris[TriIdx].Vertex2.Point.X, RenderDataTris[TriIdx].Vertex2.Point.Y, RenderDataTris[TriIdx].Vertex2.Point.Z, RenderDataTris[TriIdx].Vertex2.W,
                    RenderDataTris[TriIdx].Vertex3.Point.X, RenderDataTris[TriIdx].Vertex3.Point.Y, RenderDataTris[TriIdx].Vertex3.Point.Z, RenderDataTris[TriIdx].Vertex3.W,
                    RenderDataTris[TriIdx].Vertex1.Color.X, RenderDataTris[TriIdx].Vertex1.Color.Y, RenderDataTris[TriIdx].Vertex1.Color.Z,
                    RenderDataTris[TriIdx].Vertex2.Color.X, RenderDataTris[TriIdx].Vertex2.Color.Y, RenderDataTris[TriIdx].Vertex2.Color.Z,
                    RenderDataTris[TriIdx].Vertex3.Color.X, RenderDataTris[TriIdx].Vertex3.Color.Y, RenderDataTris[TriIdx].Vertex3.Color.Z);

            }
        }

        for (FOccludedMeshData OccludedMeshData : FrameOccludedMeshDatas)
        {
            std::vector<FRenderDataLine> RenderDataLines = OccludedMeshData.MeshComp->GetRenderDataLines();

            for (int LineIdx = 0; LineIdx < RenderDataLines.size(); LineIdx++)
            {
                App::DrawLine(
                    RenderDataLines[LineIdx].Point1.X,
                    RenderDataLines[LineIdx].Point1.Y,
                    RenderDataLines[LineIdx].Point2.X,
                    RenderDataLines[LineIdx].Point2.Y,
                    RenderDataLines[LineIdx].Color.X,
                    RenderDataLines[LineIdx].Color.Y,
                    RenderDataLines[LineIdx].Color.Z);

            }

            std::vector<FRenderDataTri> RenderDataTris = OccludedMeshData.MeshComp->GetRenderDataTris();

            for (int TriIdx = 0; TriIdx < RenderDataTris.size(); TriIdx++)
            {
                App::DrawTriangle(
                    RenderDataTris[TriIdx].Vertex1.Point.X, RenderDataTris[TriIdx].Vertex1.Point.Y, RenderDataTris[TriIdx].Vertex1.Point.Z, RenderDataTris[TriIdx].Vertex1.W,
                    RenderDataTris[TriIdx].Vertex2.Point.X, RenderDataTris[TriIdx].Vertex2.Point.Y, RenderDataTris[TriIdx].Vertex2.Point.Z, RenderDataTris[TriIdx].Vertex2.W,
                    RenderDataTris[TriIdx].Vertex3.Point.X, RenderDataTris[TriIdx].Vertex3.Point.Y, RenderDataTris[TriIdx].Vertex3.Point.Z, RenderDataTris[TriIdx].Vertex3.W,
                    RenderDataTris[TriIdx].Vertex1.Color.X, RenderDataTris[TriIdx].Vertex1.Color.Y, RenderDataTris[TriIdx].Vertex1.Color.Z,
                    RenderDataTris[TriIdx].Vertex2.Color.X, RenderDataTris[TriIdx].Vertex2.Color.Y, RenderDataTris[TriIdx].Vertex2.Color.Z,
                    RenderDataTris[TriIdx].Vertex3.Color.X, RenderDataTris[TriIdx].Vertex3.Color.Y, RenderDataTris[TriIdx].Vertex3.Color.Z - 0.2f);

            }
            GSphereMeshComp* SphereMeshComp = (GSphereMeshComp*)OccludedMeshData.MeshComp;

            bool bShouldDrawBounds = true;
            for (FSilhouetteNode SilhouetteNodeFirstDegree : SphereMeshComp->SilhouetteNodeTree.Nodes)
            {
                DrawTriangle(SilhouetteNodeFirstDegree.TriangleScreenPointA, SilhouetteNodeFirstDegree.TriangleScreenPointB, SilhouetteNodeFirstDegree.TriangleScreenPointC, math::MVector3::GetColorRed());
                if (bShouldDrawBounds) DrawBounds(SilhouetteNodeFirstDegree.MinBounds.X, SilhouetteNodeFirstDegree.MinBounds.Y, SilhouetteNodeFirstDegree.MaxBounds.X, SilhouetteNodeFirstDegree.MaxBounds.Y, math::MVector3::GetColorGold());

                for (FSilhouetteNode SilhouetteNodeSecondDegree : SilhouetteNodeFirstDegree.Nodes)
                {
                    DrawTriangle(SilhouetteNodeSecondDegree.TriangleScreenPointA, SilhouetteNodeSecondDegree.TriangleScreenPointB, SilhouetteNodeSecondDegree.TriangleScreenPointC, math::MVector3::GetColorRed());
                    if (bShouldDrawBounds) DrawBounds(SilhouetteNodeSecondDegree.MinBounds.X, SilhouetteNodeSecondDegree.MinBounds.Y, SilhouetteNodeSecondDegree.MaxBounds.X, SilhouetteNodeSecondDegree.MaxBounds.Y, math::MVector3::GetColorGold());
                    bShouldDrawBounds = false;
                }
            }

            if (SphereMeshComp != nullptr)
            {
                math::MVector2 SphereScreenMin = SphereMeshComp->GetSphereScreenMin();
                math::MVector2 SphereScreenMax = SphereMeshComp->GetSphereScreenMax();

                App::Print(SphereScreenMin.X, SphereScreenMax.Y, std::string("Z: " + std::to_string(SphereMeshComp->GetSphereZValue())).c_str(), 1.0f, 0.0f, 0.0f);

                DrawXAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y);
                DrawCircleAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y, SphereMeshComp->MaxScreenRadius);
                //DrawCircleAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y, SphereMeshComp->ScreenSphereCenter.X - SphereMeshComp->GetSphereScreenMin().X);
                //DrawCircleAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y, SphereMeshComp->GetSphereScreenMax().X - SphereMeshComp->ScreenSphereCenter.X);
                //DrawCircleAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y, SphereMeshComp->ScreenSphereCenter.Y - SphereMeshComp->GetSphereScreenMin().Y);
                //DrawCircleAtPosition(SphereMeshComp->ScreenSphereCenter.X, SphereMeshComp->ScreenSphereCenter.Y, SphereMeshComp->GetSphereScreenMax().Y - SphereMeshComp->ScreenSphereCenter.Y);
            }
        }

        FrameOccludedMeshDatas.clear();
    }

    math::MMatrix4x4 GRenderManagerComp::GetViewMatrix() const
    {
        return ViewMatrix;
    }
    math::MMatrix4x4 GRenderManagerComp::GetProjectionMatrix() const
    {
        return ProjectionMatrix;
    }

    math::MMatrix4x4 GRenderManagerComp::BuildProjectionMatrix()
    {
        // Parameters for the perspective projection
        float FOV = 80.0f; // Field of View, in degrees
        float AspectRatio = static_cast<float>(APP_VIRTUAL_WIDTH) / APP_VIRTUAL_HEIGHT; // Aspect ratio of the viewport
        float NearPlane = 0.1f; // Near clipping plane
        float FarPlane = 100.0f; // Far clipping plane

        // Compute the perspective projection matrix
        return math::MMatrix4x4::CreatePerspectiveProjectionMatrix(FOV, AspectRatio, NearPlane, FarPlane);
    }

    void GRenderManagerComp::DrawXAtPosition(float X, float Y)
    {
        float size = 10.0f;
        App::DrawLine(X - size, Y - size, X + size, Y + size, 1, 0.5, 1);
        App::DrawLine(X - size, Y + size, X + size, Y - size, 1, 0.5, 1);
    }
    void GRenderManagerComp::DrawCircleAtPosition(float X, float Y, float Radius)
    {
        float CircleDetail = 100;
        for (int LineIdx = 0; LineIdx < CircleDetail; LineIdx++)
        {
            float Theta1 = math::M_DEG360 * ((LineIdx) / CircleDetail);
            float Theta2 = math::M_DEG360 * ((LineIdx + 1) / CircleDetail);
            float RadialX1 = Radius * std::cosf(Theta1);
            float RadialY1 = Radius * std::sinf(Theta1);
            float RadialX2 = Radius * std::cosf(Theta2);
            float RadialY2 = Radius * std::sinf(Theta2);
            App::DrawLine(X + RadialX1, Y + RadialY1, X + RadialX2, Y + RadialY2, 1.0, 0.5, 0.5);
        }
    }
    void GRenderManagerComp::DrawBounds(float MinX, float MinY, float MaxX, float MaxY, math::MVector3 Color)
    {
        App::DrawLine(
            MinX, MinY,
            MinX, MaxY,
            Color.X, Color.Y, Color.Z);

        App::DrawLine(
            MinX, MaxY,
            MaxX, MaxY,
            Color.X, Color.Y, Color.Z);

        App::DrawLine(
            MaxX, MinY,
            MaxX, MaxY,
            Color.X, Color.Y, Color.Z);

        App::DrawLine(
            MinX, MinY,
            MaxX, MinY,
            Color.X, Color.Y, Color.Z);
    }
    void GRenderManagerComp::DrawTriangle(math::MVector3 PointA, math::MVector3 PointB, math::MVector3 PointC, math::MVector3 Color)
    {
        App::DrawLine(
            PointA.X,
            PointA.Y,
            PointB.X,
            PointB.Y,
            Color.X, Color.Y, Color.Z);

        App::DrawLine(
            PointA.X,
            PointA.Y,
            PointC.X,
            PointC.Y,
            Color.X, Color.Y, Color.Z);

        App::DrawLine(
            PointB.X,
            PointB.Y,
            PointC.X,
            PointC.Y,
            Color.X, Color.Y, Color.Z);
    }
    void GRenderManagerComp::AddOccludedMeshData(GMeshComp* MeshComp)
    {
        GSphereMeshComp* SphereMeshComp = (GSphereMeshComp*)MeshComp;

        if (SphereMeshComp == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: Only SphereMeshComps can be Occluded");
            return;
        }

        FOccludedMeshData OccludedMeshData = FOccludedMeshData();

        OccludedMeshData.MeshComp = MeshComp;
        OccludedMeshData.MeshZValue = SphereMeshComp->GetSphereZValue();
        OccludedMeshData.ScreenMin = SphereMeshComp->GetSphereScreenMin();
        OccludedMeshData.ScreenMax = SphereMeshComp->GetSphereScreenMax();

        bool bIsMeshInserted = false;
        for (int FrameOccludedMeshDataIdx = 0; FrameOccludedMeshDataIdx < FrameOccludedMeshDatas.size(); FrameOccludedMeshDataIdx++)
        {
            // Check Z is greater than current idx Z
            if (FrameOccludedMeshDatas[FrameOccludedMeshDataIdx].MeshZValue
        >
                OccludedMeshData.MeshZValue)
            {
                if (FrameOccludedMeshDataIdx < FrameOccludedMeshDatas.size() - 1)
                {
                    if (FrameOccludedMeshDatas[FrameOccludedMeshDataIdx + 1].MeshZValue < OccludedMeshData.MeshZValue)
                    {
                        FrameOccludedMeshDatas.insert(FrameOccludedMeshDatas.begin() + FrameOccludedMeshDataIdx, OccludedMeshData);
                        return;
                    }
                }
                else
                {
                    FrameOccludedMeshDatas.insert(FrameOccludedMeshDatas.begin() + FrameOccludedMeshDataIdx, OccludedMeshData);
                    return;
                }

            }

        }

        FrameOccludedMeshDatas.push_back(OccludedMeshData);
    }
}
