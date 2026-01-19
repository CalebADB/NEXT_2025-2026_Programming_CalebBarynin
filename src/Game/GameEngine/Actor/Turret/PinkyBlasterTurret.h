#ifndef _APINKYBLASTERTURRET_H
#define _APINKYBLASTERTURRET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Turret/Turret.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	class APinkyBlasterTurret : public ATurret
	{
	private:
		GSphereMeshComp* SphereBodyMeshComp = nullptr;
		float SphereShapeOffset = 1.0f;


	public:
		APinkyBlasterTurret(const std::string & Name)
			:
			ATurret(Name)
		{
		};

		virtual void Begin();
		void Initialize();

	public:


	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	private:

	};
};

#endif //_APINKYBLASTERTURRET_H