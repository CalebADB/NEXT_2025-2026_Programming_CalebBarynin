#include "Trigger.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void ATrigger::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GTriggerPhysicalComp>(std::string("TriggerPhysicalComp"));
        AttachComp(this, PhysicalComp);
    }
    void ATrigger::Initialize(math::MVector3 Velocity)
    {
        PhysicalComp->Initialize(0.0f, Velocity);
    }

    void ATrigger::Update(float deltaTime)
    {
        AActor::Update(deltaTime);
    }
    void ATrigger::Render()
    {
        AActor::Render();
    }

    void ATrigger::ResetCollision()
    {
        bIsColliding = false;
    }

    void ATrigger::AddMarkedPhysicalComps(GPhysicalComp* PhysicalComp)
    {
        MarkedPhysicalComps.push_back(PhysicalComp);
    }

    void ATrigger::AddMarkedActorNames(std::string ActorName)
    {
        MarkedActorNames.push_back(ActorName);
    }

    void ATrigger::CheckMarkedPhysicalComps(GPhysicalComp* PhysicalComp)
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

    bool ATrigger::GetIsColliding()
    {
        return bIsColliding;
    }

};
