#include "CubeMeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void GCubeMeshComp::Initialize(float Length, math::MVector3 Color, bool bIsLengthRadius)
    {
        this->Length = Length;
        this->Color = Color;
        this->bIsLengthRadius = bIsLengthRadius;

        BuildVertexData();
    }

    void GCubeMeshComp::Destroy()
    {
        GMeshComp::Destroy();
    }

    void GCubeMeshComp::RenderSceneData()
    {
        GMeshComp::RenderSceneData();
    }

    void GCubeMeshComp::BuildRenderDataBuffer()
    {
        GMeshComp::BuildRenderDataBuffer();

        if (!bIsVisible)
        {
            return;
        }

        BuildGridRenderDataBuffer();
    }

    void GCubeMeshComp::SetColor(math::MVector3 Color)
    {
        this->Color = Color;
    }

    void GCubeMeshComp::BuildVertexData()
    {
        float CenterOffset = 0.0f;
        if (bIsLengthRadius)
        {
            CenterOffset = (Length * 0.707f) / 2.0f;
            debug::Output(debug::EOutputType::Always, "no code for Length is Radius");
        }
        else
        {
            CenterOffset = Length / 2.0f;
        }

        VertexLUF = math::MVector3(CenterOffset, CenterOffset, CenterOffset);
        VertexLUB = math::MVector3(CenterOffset, CenterOffset, -CenterOffset);
        VertexLDF = math::MVector3(CenterOffset, -CenterOffset, CenterOffset);
        VertexLDB = math::MVector3(CenterOffset, -CenterOffset, -CenterOffset);
        VertexRUF = math::MVector3(-CenterOffset, CenterOffset, CenterOffset);
        VertexRUB = math::MVector3(-CenterOffset, CenterOffset, -CenterOffset);
        VertexRDF = math::MVector3(-CenterOffset, -CenterOffset, CenterOffset);
        VertexRDB = math::MVector3(-CenterOffset, -CenterOffset, -CenterOffset);

    }

    void GCubeMeshComp::BuildGridRenderDataBuffer()
    {
        math::MVector3 GlobalCenter = GetGlobalTransformData().Position;
        math::MQuaternion GlobalRotation = GetGlobalTransformData().Rotation;
        math::MVector3 GlobalScale = GetGlobalTransformData().Scale;

        math::MVector3 CameraPosition = GAMEWORLD->GameManagerComp->GetPlayer()->GetActiveCamera()->GetRenderCameraGlobalTransform().Position;

        math::MVector3 SphereToCamera = CameraPosition - GlobalCenter;
        math::MVector3 SphereToCameraDir = (SphereToCamera).GetNormalized();

        math::MVector3 DisplacementVertexLUF = (VertexLUF).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexLUB = (VertexLUB).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexLDF = (VertexLDF).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexLDB = (VertexLDB).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexRUF = (VertexRUF).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexRUB = (VertexRUB).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexRDF = (VertexRDF).GetRotatedBy(GlobalRotation);
        math::MVector3 DisplacementVertexRDB = (VertexRDB).GetRotatedBy(GlobalRotation);

        math::MVector3 GlobalVertexLUF = GlobalCenter + DisplacementVertexLUF;
        math::MVector3 GlobalVertexLUB = GlobalCenter + DisplacementVertexLUB;
        math::MVector3 GlobalVertexLDF = GlobalCenter + DisplacementVertexLDF;
        math::MVector3 GlobalVertexLDB = GlobalCenter + DisplacementVertexLDB;
        math::MVector3 GlobalVertexRUF = GlobalCenter + DisplacementVertexRUF;
        math::MVector3 GlobalVertexRUB = GlobalCenter + DisplacementVertexRUB;
        math::MVector3 GlobalVertexRDF = GlobalCenter + DisplacementVertexRDF;
        math::MVector3 GlobalVertexRDB = GlobalCenter + DisplacementVertexRDB;

        if (!bIsWireframe)
        {
            // Left-Right Side
            math::MVector3 LeftSideNormal = DisplacementVertexLUF - DisplacementVertexRUF;
            float LeftSideDotProduct = -math::MVector3::CalcDotProduct(LeftSideNormal - SphereToCamera, LeftSideNormal);
            if (LeftSideDotProduct > 0.0f) // LeftSide
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLUB, GlobalVertexLDF, LeftSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexLDF, GlobalVertexLDB, LeftSideDotProduct);
            }
            else // Right Side
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexRUF, GlobalVertexRUB, GlobalVertexRDF, -LeftSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexRUB, GlobalVertexRDF, GlobalVertexRDB, -LeftSideDotProduct);
            }

            // Up-Down Side
            math::MVector3 UpSideNormal = DisplacementVertexLUF - DisplacementVertexLDF;
            float UpSideDotProduct = -math::MVector3::CalcDotProduct(UpSideNormal - SphereToCamera, UpSideNormal);
            if (UpSideDotProduct > 0.0f) // Up Side
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLUB, GlobalVertexRUF, UpSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexRUF, GlobalVertexRUB, UpSideDotProduct);
            }
            else // Down Side;
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexLDF, GlobalVertexLDB, GlobalVertexRDF, UpSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexLDB, GlobalVertexRDF, GlobalVertexRDB, UpSideDotProduct);
            }

            // Front-Back Side
            math::MVector3 FrontSideNormal = DisplacementVertexLUF - DisplacementVertexLUB;
            float FrontSideDotProduct = -math::MVector3::CalcDotProduct(FrontSideNormal - SphereToCamera, FrontSideNormal);
            if (FrontSideDotProduct > 0.0f) // Front Side
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLDF, GlobalVertexRUF, FrontSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexLDF, GlobalVertexRUF, GlobalVertexRDF, FrontSideDotProduct);
            }
            else // Back Side;
            {
                BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexLDB, GlobalVertexRUB, FrontSideDotProduct);
                BuildSphereTriRenderDataBuffer(GlobalVertexLDB, GlobalVertexRUB, GlobalVertexRDB, FrontSideDotProduct);
            }
        }
        else
        {
            math::MVector3 LeftSideNormal = DisplacementVertexLUF - DisplacementVertexRUF;
            float LeftSideDotProduct = -math::MVector3::CalcDotProduct(LeftSideNormal - SphereToCamera, LeftSideNormal);
            math::MVector3 UpSideNormal = DisplacementVertexLUF - DisplacementVertexLDF;
            float UpSideDotProduct = -math::MVector3::CalcDotProduct(UpSideNormal - SphereToCamera, UpSideNormal);
            math::MVector3 FrontSideNormal = DisplacementVertexLUF - DisplacementVertexLUB;
            float FrontSideDotProduct = -math::MVector3::CalcDotProduct(FrontSideNormal - SphereToCamera, FrontSideNormal);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLUB, GlobalVertexLDF, LeftSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexLDF, GlobalVertexLDB, LeftSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexRUF, GlobalVertexRUB, GlobalVertexRDF, -LeftSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexRUB, GlobalVertexRDF, GlobalVertexRDB, -LeftSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLUB, GlobalVertexRUF, UpSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexRUF, GlobalVertexRUB, UpSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLDF, GlobalVertexLDB, GlobalVertexRDF, UpSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLDB, GlobalVertexRDF, GlobalVertexRDB, UpSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUF, GlobalVertexLDF, GlobalVertexRUF, FrontSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLDF, GlobalVertexRUF, GlobalVertexRDF, FrontSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLUB, GlobalVertexLDB, GlobalVertexRUB, FrontSideDotProduct);
            BuildSphereTriRenderDataBuffer(GlobalVertexLDB, GlobalVertexRUB, GlobalVertexRDB, FrontSideDotProduct);

        }
    }

    void GCubeMeshComp::BuildSphereTriRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, math::MVector3 Vertex3, float DotProduct)
    {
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
}
