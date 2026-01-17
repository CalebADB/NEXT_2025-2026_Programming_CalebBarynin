#include "Turret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ATurret::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GTriggerPhysicalComp>(std::string("TriggerPhysicalComp"));
        AttachComp(this, PhysicalComp);
    }
    void ATurret::Initialize(math::MVector3 Velocity)
    {
        PhysicalComp->Initialize(0.0f, Velocity);
    }

    void ATurret::Update(float deltaTime)
    {
        AActor::Update(deltaTime);
    }
    void ATurret::Render()
    {
        AActor::Render();
    }

    void ATurret::ResetCollision()
    {
        bIsColliding = false;
    }

    void ATurret::AddMarkedPhysicalComps(GPhysicalComp* PhysicalComp)
    {
        MarkedPhysicalComps.push_back(PhysicalComp);
    }

    void ATurret::AddMarkedActorNames(std::string ActorName)
    {
        MarkedActorNames.push_back(ActorName);
    }

    void ATurret::CheckMarkedPhysicalComps(GPhysicalComp* PhysicalComp)
    {
        std::string ActorName = PhysicalComp->GetActorRoot()->GetName();

        auto PointerIter = std::find(MarkedPhysicalComps.begin(), MarkedPhysicalComps.end(), PhysicalComp);
        if (PointerIter != MarkedPhysicalComps.end()) {
            bIsColliding = true;
            return;
        }

        auto NameIter = std::find(MarkedActorNames.begin(), MarkedActorNames.end(), ActorName);
        if (NameIter != MarkedActorNames.end()) {
            bIsColliding = true;
            return;
        }
    }

    bool ATurret::GetIsColliding()
    {
        return bIsColliding;
    }

};
