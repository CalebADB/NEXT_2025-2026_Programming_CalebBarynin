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

	class FSilouetteNode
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
		std::vector<FSilouetteNode> Nodes;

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

	protected:
		std::vector<FRenderDataLine> RenderDataLines;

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
		bool GetIsVisible() const;
		bool GetIsOcclusionPermitted() const;
		void SetIsVisible(bool bIsVisible);
		void SetIsOcclusionPermitted(bool bIsOcclusionPermitted);
		std::vector<FRenderDataLine> GetRenderDataLines() const;
	
	};
};

#endif //_GMESHCOMP_H