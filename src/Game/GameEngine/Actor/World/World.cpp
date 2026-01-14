#include "World.h"

#include "GameEngine/Comp/Manager/Game/GameManager.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"

namespace ge
{
    void AWorld::BeginWorld()
    {
        AWorld::Begin();
       
        frame = -1;

        PhysicsManagerComp = NewComp<GPhysicsManagerComp>("PhysicsManagerComp");
        AttachComp(this, PhysicsManagerComp);

        RenderManagerComp = NewComp<GRenderManagerComp>("RenderManagerComp");
        AttachComp(this, RenderManagerComp);

        UIManagerComp = NewComp<GUIManagerComp>("UIManagerComp");
        AttachComp(this, UIManagerComp);

        GameManagerComp = NewComp<GGameManagerComp >("GameManagerComp");
        AttachComp(this, GameManagerComp);

        GameManagerComp->Initialize(UIManagerComp, RenderManagerComp);
    }


    void AWorld::UpdateWorld(float deltaTime)
	{
        frame++;

        debug::Output(debug::EOutputType::Update, "____________");
        debug::Output(debug::EOutputType::Update, "Update_%05d ", frame);
            
        if (bIsPhysicsPausedPressed)
        {
            if (!App::IsKeyPressed(App::KEY_P))
            {
                bIsPhysicsPausedPressed = false;
                bIsPhysicsPaused = !bIsPhysicsPaused;
            }
        }
        else
        {
            if (App::IsKeyPressed(App::KEY_P))
            {
                bIsPhysicsPausedPressed = true;
            }
        }

        //
        GameManagerComp->HandleGame(deltaTime);
        UpdateGlobalTransform();
        Update(deltaTime);
        UpdateGlobalTransform();
        if (!bIsPhysicsPaused)
        {
            PhysicsManagerComp->HandleForces(deltaTime);
            PhysicsManagerComp->HandleDisplacement(deltaTime);
        }
        UpdateGlobalTransform();
        PhysicsManagerComp->CheckCollisions();

        UIManagerComp->UpdateUI();

        if ((frame % 10) == 0)
        {
            HandleGarbage();
        }
    }
    void AWorld::RenderWorld()
    {        
        UpdateGlobalTransform();
        RenderManagerComp->Render();
        AActor::Render();
        RenderManagerComp->PostProcess();
        UIManagerComp->RenderUI();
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
        //debug::Output(debug::EOutputType::Update, "Pre garbage  ObjectCount: %d", ObjectCount);

        Objects.erase(
            std::remove_if(Objects.begin(), Objects.end(),
                [](const std::unique_ptr<GObject>& ObjectPtr)
                {
                    return !ObjectPtr->GetIsAlive();
                }
            ),
            Objects.end()
        );

        //ObjectCount = Objects.size();
        //debug::Output(debug::EOutputType::Update, "Post garbage ObjectCount: %d", ObjectCount);
    }
};
