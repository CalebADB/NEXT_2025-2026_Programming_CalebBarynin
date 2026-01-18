#ifndef _GSHAPECOMP_H
#define _GSHAPECOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Scene/SceneComp.h"

#include "GameEngine/Comp/Scene/Mesh/SphereMeshComp.h"
#include "GameEngine/Comp/Scene/Mesh/CubeMeshComp.h"
#include "GameEngine/Comp/Scene/Mesh/CylinderMeshComp.h"
#include "GameEngine/Comp/Scene/Mesh/ConeMeshComp.h"
#include "GameEngine/Comp/Scene/Mesh/TorusMeshComp.h"


namespace ge
{
	enum EShapeType
	{
		Sphere,
		Cube,
		Cylinder
	};

	class GShapeComp : public GSceneComp
	{
	private:
		math::MVector3 Color = math::MVector3(1,0,1);

	protected:
		GMeshComp* MeshComp = nullptr;

	public:
		GShapeComp(const std::string& Name)
			:
			GSceneComp(Name)
		{}
		void Initialize(bool bIsVisible, math::MVector3 Color);

	protected:
		virtual void RenderSceneData();


	public:
		virtual bool GetIsVisible() const;
		math::MVector3 GetColor() const;
		virtual float GetMaxSize() const = 0;
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition) = 0;
	};

	class GSphereShapeComp : public GShapeComp
	{
	private:
		// Shape Params
		float Radius = 0;

	public:
		GSphereShapeComp(const std::string& Name)
			:
			GShapeComp(Name)
		{}
		virtual void Begin();
		void Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);
		
	public:
		float GetRadius() const { return Radius; }
		float GetMaxSize() const { return Radius; }
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition);
	};

	class GCubeShapeComp : public GShapeComp
	{
	private:
		// Shape Params
		float Radius = 0;

	public:
		GCubeShapeComp(const std::string& Name)
			:
			GShapeComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);

	public:
		float GetRadius() const { return Radius; }
		float GetMaxSize() const { return Radius; }
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition);
	};

	class GCylinderShapeComp : public GShapeComp
	{
	private:
		// Shape Params
		float Radius = 0;

	public:
		GCylinderShapeComp(const std::string& Name)
			:
			GShapeComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);

	public:
		float GetRadius() const { return Radius; }
		float GetMaxSize() const { return Radius; }
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition);
	};

	class GConeShapeComp : public GShapeComp
	{
	private:
		// Shape Params
		float Radius = 0;

	public:
		GConeShapeComp(const std::string& Name)
			:
			GShapeComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);

	public:
		float GetRadius() const { return Radius; }
		float GetMaxSize() const { return Radius; }
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition);
	};

	class GTorusShapeComp : public GShapeComp
	{
	private:
		// Shape Params
		float Radius = 0;

	public:
		GTorusShapeComp(const std::string& Name)
			:
			GShapeComp(Name)
		{
		}
		virtual void Begin();
		void Initialize(float Radius, bool bIsVisible, math::MVector3 Color, bool bIsOcclusionPermitted, bool bShouldChoseSlices = false, int CustomLongitudeSliceCount = 0, int CustomLatitudeSliceCount = 0);

	public:
		float GetRadius() const { return Radius; }
		float GetMaxSize() const { return Radius; }
		virtual float GetSignedDistanceFrom(math::MVector3 GlobalPosition);
	};
};

#endif //_GSHAPECOMP_H