#ifndef _GCYLINDERMESHCOMP_H
#define _GCYLINDERMESHCOMP_H

#include <vector>

#include "GameEngine/Comp/Scene/Mesh/MeshComp.h"

namespace ge
{
	class GCylinderMeshComp : public GMeshComp
	{
	private:
		const int MinLongitudeSliceCount = 8;
		const int MinLatitudeSliceCount = 5;
		int LongitudeSliceCount = MinLongitudeSliceCount;
		int LatitudeSliceCount = MinLatitudeSliceCount;

		float Radius = 1.0f;
		math::MVector3 Color = math::MVector3(1, 0, 1);

		bool bShouldChooseSlices = false;
		int CustomLongitudeSliceCount = 0;
		int CustomLatitudeSliceCount = 0;

		const math::MVector3 LocalNorthPole = math::MVector3::UpVector();
		std::vector<std::vector<math::MQuaternion>> RadialGrid;
		std::vector<std::vector<math::MVector3>> DisplacementGrid;
		std::vector<std::vector<float>> DotProductGrid;

		math::MVector2 ScreenMin = math::MVector2::ZeroVector();
		math::MVector2 ScreenMax = math::MVector2::ZeroVector();
		float MinScreenXDotProductLimit = -10.0f;
		float MaxScreenXDotProductLimit = -10.0f;
		float MinScreenYDotProductLimit = -10.0f;
		float MaxScreenYDotProductLimit = -10.0f;
		float SphereZValue = 0.0f;
		int LimitSelection = 0;

		bool bShouldDrawSilhouette = false;
		bool bIsSilhouetteFrozen = false;
		math::MVector3 SilhouetteSphereToCamera = math::MVector3::ZeroVector();
		math::MVector3 SilhouetteSphereToCameraDir = math::MVector3::ZeroVector();

	public:
		math::MVector3 ScreenSphereCenter = math::MVector3::ZeroVector();
		float MaxScreenRadius = 1.0f;
		math::MVector3 MaxScreenSphereCoord = math::MVector3::ZeroVector();
		FSilhouetteNode SilhouetteNodeTree;

	public:
		GCylinderMeshComp(const std::string& Name)
			:
			GMeshComp(Name)
		{
		};

		void Initialize(float Radius, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChooseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);
		virtual void Destroy();

	protected:
		virtual void RenderSceneData();
		virtual void BuildRenderDataBuffer();

	public:
		float GetSphereZValue() { return SphereZValue; };
		math::MVector2 GetSphereScreenMin() { return ScreenMin; };
		math::MVector2 GetSphereScreenMax() { return ScreenMax; };

	private:
		void BuildRadialGrid();
		void BuildSilhouetteTree();

		void BuildGridRenderDataBuffer();
		void BuildSphereLineRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, float DotProduct, bool bIsPole);
		void BuildSphereTriRenderDataBuffer(math::MVector3 Vertex1, math::MVector3 Vertex2, math::MVector3 Vertex3, float DotProduct);

		void FreeFrameRenderData();
	};
};

#endif //_GCYLINDERMESHCOMP_H