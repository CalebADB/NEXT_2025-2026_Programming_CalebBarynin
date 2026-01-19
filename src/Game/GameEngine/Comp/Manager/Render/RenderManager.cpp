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

        debug::Output(debug::EOutputType::Always, "ERROR: MeshComp_%s was not in MeshComps", MeshComp->GetCharName());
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

        // Get camera orientation and position
        math::MQuaternion CamOrientation = GameCameraComp->GetRenderCameraGlobalTransform().Rotation;
        math::MVector3 CamPosition = GameCameraComp->GetRenderCameraGlobalTransform().Position; // Ensure this method exists in GSceneComp or GCameraComp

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
                debug::Output(debug::EOutputType::Always, "Error: GetIsOcclusionPermitted should not be true");
                continue;
            }

            const std::vector<FRenderDataLine>& RenderDataLines = MeshComp->GetRenderDataLines();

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

            const std::vector<FRenderDataTri>& RenderDataTris = MeshComp->GetRenderDataTris();

            int TriIdxIncrement = 1;
            if (MeshComp->GetIsWireframe()) TriIdxIncrement = 2;

            for (int TriIdx = 0; TriIdx < RenderDataTris.size(); TriIdx += TriIdxIncrement)
            {
                App::DrawTriangle(
                    RenderDataTris[TriIdx].Vertex1.Point.X, RenderDataTris[TriIdx].Vertex1.Point.Y, RenderDataTris[TriIdx].Vertex1.Point.Z, RenderDataTris[TriIdx].Vertex1.W,
                    RenderDataTris[TriIdx].Vertex2.Point.X, RenderDataTris[TriIdx].Vertex2.Point.Y, RenderDataTris[TriIdx].Vertex2.Point.Z, RenderDataTris[TriIdx].Vertex2.W,
                    RenderDataTris[TriIdx].Vertex3.Point.X, RenderDataTris[TriIdx].Vertex3.Point.Y, RenderDataTris[TriIdx].Vertex3.Point.Z, RenderDataTris[TriIdx].Vertex3.W,
                    RenderDataTris[TriIdx].Vertex1.Color.X, RenderDataTris[TriIdx].Vertex1.Color.Y, RenderDataTris[TriIdx].Vertex1.Color.Z,
                    RenderDataTris[TriIdx].Vertex2.Color.X, RenderDataTris[TriIdx].Vertex2.Color.Y, RenderDataTris[TriIdx].Vertex2.Color.Z,
                    RenderDataTris[TriIdx].Vertex3.Color.X - 0.3f, RenderDataTris[TriIdx].Vertex3.Color.Y - 0.3f, RenderDataTris[TriIdx].Vertex3.Color.Z - 0.3f,
                    MeshComp->GetIsWireframe());

            }
        }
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
}
