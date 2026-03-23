#ifndef _ABLUEYSHOTGUNTURRET_H
#define _ABLUEYSHOTGUNTURRET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Turret/Turret.h"

#include "GameEngine/Comp/Scene/Mesh/SphereMeshComp.h"

namespace ge
{
	class ABlueyShotgunTurret : public ATurret
	{
	private:
		GSphereMeshComp* SphereBodyMeshComp = nullptr;
		float SphereShapeOffset = 1.0f;


	public:
		ABlueyShotgunTurret(const std::string& Name)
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

#endif //_ABLUEYSHOTGUNTURRET_H