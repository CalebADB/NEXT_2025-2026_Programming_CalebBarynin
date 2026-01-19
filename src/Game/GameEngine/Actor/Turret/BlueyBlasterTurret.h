#ifndef _ABLUEYBLASTERTURRET_H
#define _ABLUEYBLASTERTURRET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Turret/Turret.h"

#include "GameEngine/Comp/Scene/Mesh/SphereMeshComp.h"

namespace ge
{
	class ABlueyBlasterTurret : public ATurret
	{
	private:
		GSphereMeshComp* SphereBodyMeshComp = nullptr;
		float SphereShapeOffset = 1.0f;


	public:
		ABlueyBlasterTurret(const std::string& Name)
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

#endif //_ABLUEYBLASTERTURRET_H