#include "DefenseForcePlanet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ADefenseForcePlanet::Begin()
    {
        ASpherePlanet::Begin();

    }

    void ADefenseForcePlanet::Initialize(std::string GameName, float Mass, math::MVector3 Velocity, float SurfaceRadius, float GravityStrength, float GravityReachRadius, math::MVector3 Color)
    {
        SetGameName(GameName);
        ASpherePlanet::Initialize(1.0f, math::MVector3::ZeroVector(), SurfaceRadius, GravityStrength, GravityReachRadius, Color);
        PhysicalComp->SetCollisionMask(ECollisionMask::BlueyPlanet);
    }

    void ADefenseForcePlanet::Update(float deltaTime)
    {
        ASpherePlanet::Update(deltaTime);
    }

    bool ADefenseForcePlanet::GetIsUnlocked()
    {
        return bIsUnlocked;
    }

    float ADefenseForcePlanet::GetBaseHealth()
    {
        return BaseHealth;
    }

    float ADefenseForcePlanet::GetHealth()
    {
        return Health;
    }
    void ADefenseForcePlanet::SetHealth(float Health)
    {
        this->Health = Health;
    }

    const std::vector<std::vector<std::string>> ADefenseForcePlanet::GetPlanetUnlockParamText() const
    {
        return PlanetLockedParamText;
    }

    void ADefenseForcePlanet::UnlockPlanet()
    {
        bIsUnlocked = true;
    }

    GTurretTrackComp* ADefenseForcePlanet::GetNearestTurretTrackComp(math::MVector3 Position)
    {
        GTurretTrackComp* NearestTurretTrack = nullptr;

        math::MVector3 PlanetCenter = GetGlobalTransformData().Position;
        math::MVector3 LocalPlanetPosition = Position - PlanetCenter;

        float DotProduct = 1.0f;
        for (GTurretTrackComp* TurretTrackComp : TurretTrackComps)
        {
            float NewDotProduct = math::MVector3::CalcDotProduct(LocalPlanetPosition.GetNormalized(), TurretTrackComp->GetAxis().GetNormalized());
            if (std::abs(NewDotProduct) < DotProduct)
            {
                DotProduct = std::abs(NewDotProduct);
                NearestTurretTrack = TurretTrackComp;
            }
        }

        if (NearestTurretTrack == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: NearestTurretTrack is nullptr");
        }

        return NearestTurretTrack;
    }

    bool ADefenseForcePlanet::AttemptPlaceTurret(ETurretType TurretType, math::MVector3 Position, float DegreeSpeed, float DegreeOffset)
    {
        GTurretTrackComp* NearestTurretTrackComp = GetNearestTurretTrackComp(Position);
        if (NearestTurretTrackComp == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: NearestTurretTrackComp is nullptr");
            return false;
        }

        switch (TurretType)
        {
        case ETurretType::BlueyBlaster:
        case ETurretType::BlueyShotgun:
        {
            return NearestTurretTrackComp->AttemptPlaceBlueyTurret(TurretType, Position);;
        }
        }
        
        return false;
    }

    void ADefenseForcePlanet::PlaceTurret(int TurretTrackIdx, ETurretType TurretType, float Radius, float DegreeAngle, float DegreeSpeed, float DegreeOffset)
    {
        if (TurretTrackIdx >= TurretTrackComps.size())
        {
            debug::Output(debug::EOutputType::Always, "Error: TurretTrackIdx_%d is outside TurretTrackComps range", TurretTrackIdx);
            return;
        }

        switch (TurretType)
        {
        case ETurretType::PinkyBlaster:
        case ETurretType::PinkyShotgun:
        {
            TurretTrackComps[TurretTrackIdx]->PlacePinkyTurret(TurretType, Radius, DegreeAngle, DegreeSpeed, DegreeOffset);
            break;
        }
        }
    }

    void ADefenseForcePlanet::SetGameEntityData(FGameEntityData GameEntityData)
    {
        this->GameEntityData = GameEntityData;

        BaseHealth = GameEntityData.Health;
        Health = GameEntityData.Health;

        PhysicalComp->SetBaseHealth(GameEntityData.Health);
        PhysicalComp->SetHealth(GameEntityData.Health);
        PhysicalComp->SetDamage(GameEntityData.Damage);
        PhysicalComp->SetReward(GameEntityData.Reward);
    }
}