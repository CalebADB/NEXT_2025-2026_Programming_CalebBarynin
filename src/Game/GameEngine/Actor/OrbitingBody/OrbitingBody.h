#ifndef _GORBITINGBODY_h
#define _GORBITINGBODY_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Scene/Mesh/EssentialMeshComp.h"
#include "GameEngine/Comp/Physics/OrbitComp.h"

namespace ge
{
	class AOrbitingBody : public AActor
	{
	private:
		GEssentialMeshComp* MeshComp = nullptr;
		GOrbitComp* OrbitComp = nullptr;
		

	public:
		AOrbitingBody(const std::string& Name)
			:
			AActor(Name)
		{};

		virtual void Begin();
		void Initialize(float Radius, float AngularSpeed, float AngularDistance = 0.0f, math::MVector3 Axis = math::MVector3::UpVector());

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		void SetEssentialShapeType(EEssentialShapeType Type, math::MVector3 Color);
	};
};

#endif //_GORBITINGBODY_h