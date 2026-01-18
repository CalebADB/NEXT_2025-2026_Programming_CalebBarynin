#include "MeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void FSilhouetteNode::SetTriangleScreenPoints()
	{
		math::MMatrix4x4 ViewMatrix = GAMEWORLD->RenderManagerComp->GetViewMatrix();
		math::MMatrix4x4 ProjectionMatrix = GAMEWORLD->RenderManagerComp->GetProjectionMatrix();
		
		TriangleScreenPointA = TrianglePointA;
		TriangleScreenPointB = TrianglePointB;
		TriangleScreenPointC = TrianglePointC;

		TriangleScreenPointA.TransformPosition(ViewMatrix);
		TriangleScreenPointB.TransformPosition(ViewMatrix);
		TriangleScreenPointC.TransformPosition(ViewMatrix);

		TriangleScreenPointA.TransformPosition(ProjectionMatrix);
		TriangleScreenPointB.TransformPosition(ProjectionMatrix);
		TriangleScreenPointC.TransformPosition(ProjectionMatrix);

		TriangleScreenPointA.X /= TriangleScreenPointA.Z;
		TriangleScreenPointA.Y /= TriangleScreenPointA.Z;
		TriangleScreenPointB.X /= TriangleScreenPointB.Z;
		TriangleScreenPointB.Y /= TriangleScreenPointB.Z;
		TriangleScreenPointC.X /= TriangleScreenPointC.Z;
		TriangleScreenPointC.Y /= TriangleScreenPointC.Z;

		TriangleScreenPointA.X = (TriangleScreenPointA.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
		TriangleScreenPointA.Y = (1 - TriangleScreenPointA.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
		TriangleScreenPointB.X = (TriangleScreenPointB.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
		TriangleScreenPointB.Y = (1 - TriangleScreenPointB.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
		TriangleScreenPointC.X = (TriangleScreenPointC.X + 1) * APP_VIRTUAL_WIDTH * 0.5f;
		TriangleScreenPointC.Y = (1 - TriangleScreenPointC.Y) * APP_VIRTUAL_HEIGHT * 0.5f;
	}

	void GMeshComp::Begin()
	{
		GSceneComp::Begin();

		GAMEWORLD->RenderManagerComp->AddMeshComp(this);
	}

	void GMeshComp::Update(float deltaTime)
	{
		GSceneComp::Update(deltaTime);
	}

	void GMeshComp::RenderSceneData()
	{
		GSceneComp::RenderSceneData();

		BuildRenderDataBuffer();
	}

	void GMeshComp::BuildRenderDataBuffer()
	{
		RenderDataLines.clear();
		RenderDataTris.clear();
	}

	void GMeshComp::Destroy()
	{
		FreeFrameRenderData();


		GAMEWORLD->RenderManagerComp->RemoveMeshComp(this);

		GSceneComp::Destroy();
	}

	bool GMeshComp::GetIsVisible() const
	{
		return bIsVisible;
	}

	bool GMeshComp::GetIsWireframe() const
	{
		return bIsWireframe;
	}

	bool GMeshComp::GetIsOcclusionPermitted() const
	{
		return bIsOcclusionPermitted;
	}

	void GMeshComp::SetIsVisible(bool bIsVisible)
	{
		this->bIsVisible = bIsVisible;
	}

	void GMeshComp::SetIsWireframe(bool bIsWireframe)
	{
		this->bIsWireframe = bIsWireframe;
	}

	void GMeshComp::SetIsOcclusionPermitted(bool bIsOcclusionPermitted)
	{
		this->bIsOcclusionPermitted = bIsOcclusionPermitted;
	}

	const std::vector <FRenderDataLine>& GMeshComp::GetRenderDataLines() const
	{
		return RenderDataLines;
	}

	const std::vector <FRenderDataTri>& GMeshComp::GetRenderDataTris() const
	{
		return RenderDataTris;
	}

	void GMeshComp::FreeFrameRenderData()
	{
		RenderDataLines.clear();
		RenderDataLines.shrink_to_fit();

		RenderDataTris.clear();
		RenderDataTris.shrink_to_fit();
	}
}
