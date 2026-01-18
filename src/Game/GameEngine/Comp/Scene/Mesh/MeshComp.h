#ifndef _GMESHCOMP_H
#define _GMESHCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Scene/SceneComp.h"

namespace ge
{
	class FRenderDataLine
	{
	public:
		math::MVector3 Point1 = math::MVector3::ZeroVector();
		math::MVector3 Point2 = math::MVector3::ZeroVector();
		math::MVector3 Color = math::MVector3::ZeroVector();

		FRenderDataLine::FRenderDataLine(
			math::MVector3 Point1,
			math::MVector3 Point2,
			math::MVector3 Color)
			:
			Point1(Point1),
			Point2(Point2),
			Color(Color)
		{
		}
	};

	class FRenderDataVertex
	{
	public:
		math::MVector3 Point = math::MVector3::ZeroVector();
		float W = 0.0f;
		math::MVector3 Color = math::MVector3::ZeroVector();

		FRenderDataVertex::FRenderDataVertex(
			math::MVector3 Point,
			float W,
			math::MVector3 Color)
			:
			Point(Point),
			W(W),
			Color(Color)
		{
		}
	};

	class FRenderDataTri
	{
	public:
		FRenderDataVertex Vertex1;
		FRenderDataVertex Vertex2;
		FRenderDataVertex Vertex3;

		FRenderDataTri::FRenderDataTri(
			FRenderDataVertex Vertex1,
			FRenderDataVertex Vertex2,
			FRenderDataVertex Vertex3)
			:
			Vertex1(Vertex1),
			Vertex2(Vertex2),
			Vertex3(Vertex3)
			{
		}
	};

	class FSilhouetteNode
	{
	public:
		// Bounds
		math::MVector2 MinBounds = math::MVector2::ZeroVector();
		math::MVector2 MaxBounds = math::MVector2::ZeroVector();

		// Triangle
		bool bIsTriangle = false;
		math::MVector3 TrianglePointA = math::MVector3::ZeroVector();
		math::MVector3 TrianglePointB = math::MVector3::ZeroVector();
		math::MVector3 TrianglePointC = math::MVector3::ZeroVector();

		math::MVector3 TriangleScreenPointA = math::MVector3::ZeroVector();
		math::MVector3 TriangleScreenPointB = math::MVector3::ZeroVector();
		math::MVector3 TriangleScreenPointC = math::MVector3::ZeroVector();

		// Sub Nodes
		std::vector<FSilhouetteNode> Nodes;

		void SetBoundsFromTriangle()
		{
			MinBounds.X = std::fminf(TriangleScreenPointA.X, std::fminf(TriangleScreenPointB.X, TriangleScreenPointC.X));
			MinBounds.Y = std::fminf(TriangleScreenPointA.Y, std::fminf(TriangleScreenPointB.Y, TriangleScreenPointC.Y));

			MaxBounds.X = std::fmaxf(TriangleScreenPointA.X, std::fmaxf(TriangleScreenPointB.X, TriangleScreenPointC.X));
			MaxBounds.Y = std::fmaxf(TriangleScreenPointA.Y, std::fmaxf(TriangleScreenPointB.Y, TriangleScreenPointC.Y));
		}

		void SetTriangleScreenPoints();
	};

	class GMeshComp : public GSceneComp
	{
	protected:
		bool bIsVisible = true;
		bool bIsOcclusionPermitted = false;
		bool bIsWireframe = false;
		float ZCameraShrink = -2000.0f;
	protected:
		std::vector<FRenderDataLine> RenderDataLines;
		std::vector<FRenderDataTri> RenderDataTris;

	public:
		GMeshComp(const std::string& Name)
			:
			GSceneComp(Name)
		{};

		virtual void Begin();
		virtual void Destroy();

	protected:
		virtual void Update(float deltaTime);
		virtual void RenderSceneData();
		virtual void BuildRenderDataBuffer();

	public:
		virtual bool GetIsVisible() const;
		virtual bool GetIsWireframe() const;
		virtual bool GetIsOcclusionPermitted() const;
		virtual void SetIsVisible(bool bIsVisible);
		virtual void SetIsWireframe(bool bIsWireframe);
		virtual void SetIsOcclusionPermitted(bool bIsOcclusionPermitted);
		virtual const std::vector<FRenderDataLine>& GetRenderDataLines() const;
		virtual const std::vector<FRenderDataTri>& GetRenderDataTris() const;

	private:
		void FreeFrameRenderData();
	};
};

#endif //_GMESHCOMP_H