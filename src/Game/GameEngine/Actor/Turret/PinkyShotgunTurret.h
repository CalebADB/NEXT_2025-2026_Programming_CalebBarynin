#ifndef _APINKYSHOTGUNTURRET_H
#define _APINKYSHOTGUNTURRET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Turret/Turret.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	class APinkyShotgunTurret : public ATurret
	{
	private:
		GSphereMeshComp* SphereBodyMeshComp = nullptr;
		float SphereShapeOffset = 1.0f;


	public:
		APinkyShotgunTurret(const std::string & Name)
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