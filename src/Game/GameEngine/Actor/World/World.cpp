#include "World.h"

#include "GameEngine/Actor/Projectile/BlueyBullet.h"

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
            App::IsKeyPressed(App::KEY_I))
        {
            bShouldCreateObjects = true;
            bShouldCreateObjectsPressed = true;
        }
        else if (bShouldCreateObjectsPressed &&
            !App::IsKeyPressed(App::KEY_I))
        {
            bShouldCreateObjectsPressed = false;
        }


        if (!bShouldDeleteObjectsPressed &&
            App::IsKeyPressed(App::KEY_O))
        {
            bShouldDeleteObjects = true;
            bShouldDeleteObjectsPressed = true;
        }
        else if (bShouldDeleteObjectsPressed &&
            !App::IsKeyPressed(App::KEY_O))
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
        auto AttachedActorsIter = std::find(AttachedActors.begin(), AttachedActors.end(), Actor);
        if (AttachedActorsIter != AttachedActors.end())
        {
            AttachedActors.erase(AttachedActorsIter);
            //debug::Output(debug::EOutputType::Always, "Warning: Actor_%s is not attached to world", Actor->GetCharName());
        }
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
        ABlueyBullet* Bullet = SpawnActor<ABlueyBullet>(std::string("BlueyBlasterBullet"), this, math::MVector3(2.0f, 0.0f, 2.0f), math::MQuaternion::Identity());
        Bullet->Initialize(math::MVector3::ZeroVector());

        //DebugObject = NewObject<GObject>("DebugObject");
    }
    void AWorld::DeleteDebugObjects()
    {
        //DebugObject->Destroy();
    }
};
