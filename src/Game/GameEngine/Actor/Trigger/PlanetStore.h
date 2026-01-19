#ifndef _APLANETSTORE_H
#define _APLANETSTORE_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Trigger/Trigger.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"
#include "GameEngine/Actor/Turret/Turret.h"

namespace ge
{
	class APlanetStore : public ATrigger
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;

		bool bIsTurretPurchased = false;
		ETurretType PurchaseTurretType = ETurretType::BlueyBlaster;

	public:
		APlanetStore(const std::string& Name)
			:
			ATrigger(Name)
		{
		};

		virtual void Begin();
		void Initialize(std::string PlayerName, ASpherePlanet* SpherePlanet, math::MVector3 RadialPosition, float StoreRadius);

	public:
		bool GetIsTurretPurchased() { return bIsTurretPurchased; };
		ETurretType CollectPurchase();

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	private:
		void BuildPlanetOffset(math::MVector3 RadialPosition, float PlanetRadius);
	};
};

#endif //_APLANETSTORE_H