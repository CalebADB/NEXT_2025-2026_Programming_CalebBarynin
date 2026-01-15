#include "Player.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APlayer::Begin()
    {
        AActor::Begin();

        ParticleEffect = GAMEWORLD->SpawnActor<AParticleEffect>("ParticleEffect", this, GetGlobalTransformData().Position, GetGlobalTransformData().Rotation);

        PhysicalComp = GAMEWORLD->NewComp<GPlayerPhysicalComp>(std::string("PlayerPhysicalComp"));
        AttachComp(this, PhysicalComp);

        PlanetNavigationComp = GAMEWORLD->NewComp<GPlanetNavigationComp>(std::string("PlanetNavigationComp"));
        AttachComp(this, PlanetNavigationComp);

        CameraComp = GAMEWORLD->NewComp<GCameraComp>(std::string("CameraComp"));
        AttachComp(this, CameraComp);

        ControllerComp = GAMEWORLD->NewComp<GPlayerControllerComp>(std::string("PlayerControllerComp"));
        AttachComp(this, ControllerComp);

        PlayerArmComp = GAMEWORLD->NewComp<GPlayerArmComp >(std::string("PlayerArmComp"));
        AttachComp(this, PlayerArmComp);
            
        ShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("PlayerShapeComp"));
        AttachComp(PhysicalComp, ShapeComp);
        PhysicalComp->AddShape(ShapeComp);

    }
    void APlayer::Initialize(float Mass, math::MVector3 Velocity, float PlayerRadius, math::MVector3 Color)
    {
        PhysicalComp->Initialize(Mass, Velocity);
        PlanetNavigationComp->Initialize(PhysicalComp, PlayerRadius);
        ControllerComp->Initialize(CameraComp, PhysicalComp, PlanetNavigationComp, ParticleEffect);
        ShapeComp->Initialize(PlayerRadius, true, Color, true);
        PlayerArmComp->Initialize(CameraComp, PlanetNavigationComp);
    }
    void APlayer::Update(float deltaTime)
    {
        AActor::Update(deltaTime);

        debug::Output(debug::EOutputType::Update, "Updating APlayer_%s ", GetCharName());
    }
    void APlayer::Render()
    {
        AActor::Render();

        debug::Output(debug::EOutputType::Render, "Rendering APlayer_%s ", GetCharName());
    }

    void APlayer::SetActiveCamera(EGameCameraType GameCameraType)
    {
        this->GameCameraType = GameCameraType;
        HandleActiveCamera();
    }

    void APlayer::SetInputType(EGameInputType GameInputType)
    {
        ControllerComp->SetInputType(GameInputType);
        GetActiveCamera()->SetCameraInputType(GameInputType);
    }

    void APlayer::SetCameraType(EGameCameraType GameCameraType)
    {
        GetActiveCamera()->SetCameraType(GameCameraType);
    }

    GCameraComp* APlayer::GetActiveCamera()
    {
        debug::Output(debug::EOutputType::Always, "Handle camera local coords");
        return CameraComp;
    }

    void APlayer::HandleActiveCamera()
    {
        switch (GameCameraType)
        {
        case EGameCameraType::FirstPerson:
        {
            break;
        }
        case EGameCameraType::ThirdPerson:
        {
            break;
        }
        }

        debug::Output(debug::EOutputType::Always, "Error: GameCameraType unrecognized");
    }

};
