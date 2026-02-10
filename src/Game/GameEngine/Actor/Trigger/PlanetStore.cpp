#include "PlanetStore.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include <random>

namespace ge
{
    void APlanetStore::Begin()
    {
        ATrigger::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("PlanetStoreSphereShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void APlanetStore::Initialize(std::string PlayerName, ASpherePlanet* SpherePlanet, math::MVector3 RadialPosition, float StoreRadius)
    {
        ATrigger::Initialize(math::MVector3::ZeroVector());
        ATrigger::AddMarkedActorNames(PlayerName);
       
        SpherePlanet->AttachActor(this);
        BuildPlanetOffset(RadialPosition, SpherePlanet->GetRadius());

        SphereShapeComp->Initialize(StoreRadius, true, math::MVector3::GetColorGreen(), false);
    }

    ETurretType APlanetStore::CollectPurchase()
    {
        bIsTurretPurchased = false;

        return PurchaseTurretType;
    }

    void APlanetStore::Update(float deltaTime)
    {
        ATrigger::Update(deltaTime);

        if (GetIsColliding())
        {
            if (((AMrBluey*)GAMEWORLD->GameManagerComp->GetPlayer())->AttemptPurchaseTurret(PurchaseTurretType))
            {
                bIsTurretPurchased = true;
            }
        }
    }
    void APlanetStore::Render()
    {
        ATrigger::Render();
    }

    void APlanetStore::BuildPlanetOffset(math::MVector3 RadialPosition, float PlanetRadius)
    {
        math::MTransformData TransformData = math::MTransformData::Identity();
        TransformData.Position = RadialPosition.GetNormalized() * PlanetRadius;
        TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::UpVector(), RadialPosition).GetNormalized();
        SetLocalTransformData(TransformData);
    }
};
