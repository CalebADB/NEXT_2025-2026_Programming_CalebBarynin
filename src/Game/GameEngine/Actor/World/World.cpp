#include "World.h"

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
            

        if (!bShouldCreateObjectsPressed &&
            App::IsKeyPressed(App::KEY_O))
        {
            bShouldCreateObjects = true;
            bShouldCreateObjectsPressed = true;
        }
        else if (bShouldCreateObjectsPressed &&
            !App::IsKeyPressed(App::KEY_O))
        {
            bShouldCreateObjectsPressed = false;
        }


        if (!bShouldDeleteObjectsPressed &&
            App::IsKeyPressed(App::KEY_P))
        {
            bShouldDeleteObjects = true;
            bShouldDeleteObjectsPressed = true;
        }
        else if (bShouldDeleteObjectsPressed &&
            !App::IsKeyPressed(App::KEY_P))
        {
            bShouldDeleteObjectsPressed = false;
        }

        if (bShouldCreateObjects)
        {
            //debug::Output(debug::EOutputType::Always, "Error: Frame_%d bShouldCreateObjects", frame);
            CreateDebugObjects();
            bShouldCreateObjects = false;
        }

        if (bShouldDeleteObjects)
        {
            //debug::Output(debug::EOutputType::Always, "Error: Frame_%d bShouldDeleteObjects", frame);
            DeleteDebugObjects();
            bShouldDeleteObjects = false;
        }


        if (bIsPhysicsPausedPressed)
        {
            if (!App::IsKeyPressed(App::KEY_P))
            {
                bIsPhysicsPausedPressed = false;
                bIsPhysicsPaused = !bIsPhysicsPaused;
                debug::Output(debug::EOutputType::ToScreen, "Physics Paused: %d", bIsPhysicsPaused);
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
            PhysicsManagerComp->HandlePlayerOrientation();
        }
        UpdateGlobalTransform();
        PhysicsManagerComp->CheckCollisions();

        UIManagerComp->HandleUI(deltaTime);

        if ((frame % 10) == 0)
        {
            HandleGarbage();
        }
    }
    void AWorld::RenderWorld()
    {        
        UpdateGlobalTransform();
        RenderManagerComp->BuildMatrices();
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
    void AWorld::CreateDebugObjects()
    {
        DebugObject = NewObject<GObject>("DebugObject");
    }
    void AWorld::DeleteDebugObjects()
    {
        DebugObject->Destroy();
    }
};
