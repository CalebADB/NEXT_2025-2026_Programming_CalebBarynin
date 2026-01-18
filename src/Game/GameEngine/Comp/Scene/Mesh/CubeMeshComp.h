#ifndef _GCUBEMESHCOMP_H
#define _GCUBEMESHCOMP_H

#include <vector>

#include "GameEngine/Comp/Scene/Mesh/MeshComp.h"

namespace ge
{
	class GCubeMeshComp : public GMeshComp
	{
	private:
		float Length = 0.0f;
		math::MVector3 Color = math::MVector3::GetColorMagenta();
		bool bIsLengthRadius = false;


		math::MVector3 VertexLUF = math::MVector3::ZeroVector(); // Left Up Forward
		math::MVector3 VertexLUB = math::MVector3::ZeroVector();
		math::MVector3 VertexLDF = math::MVector3::ZeroVector();
		math::MVector3 VertexLDB = math::MVector3::ZeroVector();
		math::MVector3 VertexRUF = math::MVector3::ZeroVector();
		math::MVector3 VertexRUB = math::MVector3::ZeroVector();
		math::MVector3 VertexRDF = math::MVector3::ZeroVector();
		math::MVector3 VertexRDB = math::MVector3::ZeroVector(); // Right Down Back

	public:


	public:
		GCubeMeshComp(const std::string& Name)
			:
			GMeshComp(Name)
		{
		};

		void Initialize(float Length, math::MVector3 Color, bool bIsLengthRadius = false);
		virtual void Destroy();

	protected:
		virtual void RenderSceneData();
		virtual void BuildRenderDataBuffer();

	public:
		void SetColor(math::MVector3 Color);

	private:
		void BuildVertexData();

		void BuildGridRenderDataBuffer();
		void BuildSphereTriRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, math::MVector3 Vertex3, float DotProduct);
	};
};

#endif //_GCUBEMESHCOMP_H