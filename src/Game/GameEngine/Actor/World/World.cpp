#include "World.h"

namespace ge
{
    void AWorld::BeginWorld()
    {
        ge::debug::Output(ge::debug::EOutputType::Always, "BeginWorld(), %s", Name.c_str());

    }


    void AWorld::UpdateWorld(float deltaTime)
	{
        ge::debug::Output(ge::debug::EOutputType::Always, "UpdateWorld()");
    }

    void AWorld::RenderWorld()
    {        
        ge::debug::Output(ge::debug::EOutputType::Always, "RenderWorld()");

    }

    void AWorld::RemoveActorFromWorld(AActor* Actor)
    {
        AttachedActors.remove(Actor);
    }

    void AWorld::ClearWorld()
    {
        DestroyAttachedActors();
    }


    void AWorld::HandleGarbage()
    {
        int ObjectCount = Objects.size();
        Objects.erase(
            std::remove_if(Objects.begin(), Objects.end(),
                [](const std::unique_ptr<GObject>& ObjectPtr)
                {
                    return !ObjectPtr->GetIsAlive();
                }
            ),
            Objects.end()
        );

        ObjectCount = Objects.size();
    }
};
