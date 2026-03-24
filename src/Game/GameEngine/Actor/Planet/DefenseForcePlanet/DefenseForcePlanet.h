#ifndef _ADEFENSEFORCEPLANET_H
#define _ADEFENSEFORCEPLANET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Planet/SpherePlanet/SpherePlanet.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"
#include "GameEngine/Comp/Scene/Turret/TurretTrackComp.h"

namespace ge
{
	class ADefenseForcePlanet : public ASpherePlanet
	{
	private:
		bool bIsUnlocked = false;

		float TurretTrackDisplacement = 0.2f;
		float BaseHealth = 1.0f;
		float Health = 1.0f;

	protected:
		std::vector<std::vector<std::string>> PlanetLockedParamText;

		FGameEntityData GameEntityData;


	public:
		std::vector<GTurretTrackComp*> TurretTrackComps;

	public:
		ADefenseForcePlanet(const std::string& Name)
			:
			ASpherePlanet(Name)
		{
		};

		virtual void Begin();
		void Initialize(std::string GameName, float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color);

	protected:
		virtual void Update(float deltaTime);

	public:
		bool GetIsUnlocked();
		float GetBaseHealth();
		float GetHealth();
		void SetHealth(float Health);

		const std::vector<std::vector<std::string>> GetPlanetUnlockParamText() const;
		void UnlockPlanet();
		GTurretTrackComp* GetNearestTurretTrackComp(math::MVector3 Position);
		bool AttemptPlaceTurret(ETurretType TurretType, math::MVector3 Position, float DegreeSpeed = 0.0f, float DegreeOffset = 0.0f);
		void PlaceTurret(int TurretTrackIdx, ETurretType TurretType, float Radius, float DegreeAngle, float DegreeSpeed = 0.0f, float DegreeOffset = 0.0f);
		void SetGameEntityData(FGameEntityData GameEntityData);

	protected:

	private:


	};
};

#endif //_ADEFENSEFORCEPLANET_H