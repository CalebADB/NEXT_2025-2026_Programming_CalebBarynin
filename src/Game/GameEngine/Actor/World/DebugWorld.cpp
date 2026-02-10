#include "DebugWorld.h"

namespace ge
{
    void ADebugWorld::BeginWorld()
    {
        ADebugWorld::Begin();
       
        frame = -1;
        
    }


    void ADebugWorld::UpdateWorld(float deltaTime)
	{
        frame++;

        debug::Output(debug::EOutputType::Update, "____________");
        debug::Output(debug::EOutputType::Update, "Update_%05d ", frame);
            

        if (!bShouldCreateObjectsPressed &&
            App::IsKeyPressed(App::KEY_1))
        {
            bShouldCreateObjects = true;
            bShouldCreateObjectsPressed = true;
        }
        else if (bShouldCreateObjectsPressed && 
            !App::IsKeyPressed(App::KEY_1))
        {
            bShouldCreateObjectsPressed = false;
        }


        if (!bShouldDeleteObjectsPressed &&
            App::IsKeyPressed(App::KEY_2))
        {
            bShouldDeleteObjects = true;
            bShouldDeleteObjectsPressed = true;
        }
        else if (bShouldDeleteObjectsPressed &&
            !App::IsKeyPressed(App::KEY_2))
        {
            bShouldDeleteObjectsPressed = false;
        }

        if (bShouldCreateObjects)
        {
            //debug::Output(debug::EOutputType::Always, "Error: Frame_%d bShouldCreateObjects", frame);
            CreateObjects();
            bShouldCreateObjects = false;
        }

        if (bShouldDeleteObjects)
        {
            //debug::Output(debug::EOutputType::Always, "Error: Frame_%d bShouldDeleteObjects", frame);
            DeleteObjects();
            bShouldDeleteObjects = false;
        }

        if ((frame % 10) == 0)
        {
            HandleGarbage();
        }
    }
    void ADebugWorld::RenderWorld()
    {        

    }

    void ADebugWorld::HandleGarbage()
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

    void ADebugWorld::CreateObjects()
    {
        DebugObject = NewObject<GObject>("DebugObject");
    }
    void ADebugWorld::DeleteObjects()
    {
        DebugObject->Destroy();
    }
};
