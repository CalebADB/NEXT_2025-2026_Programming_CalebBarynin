#ifndef _GESSENTIALSHAPE_H
#define _GESSENTIALSHAPE_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Scene/Mesh/EssentialMeshComp.h"

namespace ge
{
	class AEssentialShape : public AActor
	{
	private:
		GEssentialMeshComp* MeshComp = nullptr;

	public:
		AEssentialShape(const std::string& Name)
			:
			AActor(Name)
		{};

		virtual void Begin();

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	
	public:
		void SetEssentialShapeType(EEssentialShapeType Type, math::MVector3 Color);

	};
};

#endif //_GESSENTIALSHAPE_H