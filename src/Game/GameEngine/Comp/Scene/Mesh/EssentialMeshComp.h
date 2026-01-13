#ifndef _GESSENTIALMESHCOMP_H
#define _GESSENTIALMESHCOMP_H

#include "GameEngine/Comp/Scene/Mesh/MeshComp.h"

namespace ge
{
	enum struct EEssentialShapeType
	{
		Sphere,
		SpherePlanet,
		Cube,
		Cone,
		Torus,
		Dodecahedron,
		Octahedron,
		Tetrahedron,
		Icosahedron,
		Teapot,
		Default
	};

	class GEssentialMeshComp : public GMeshComp
	{
	private:
		EEssentialShapeType Type = EEssentialShapeType::Default;
		bool bIsSolid = false;
		math::MVector3 Color = math::MVector3(1, 0, 1);

	public:
		GEssentialMeshComp(const std::string& Name)
			:
			GMeshComp(Name)
		{
		};

	public:
		void SetEssentialShapeType(EEssentialShapeType Type, math::MVector3 Color);

	};

};

#endif //_GESSENTIALMESHCOMP_H