#include "Player.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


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

        FirstPersonCameraComp = GAMEWORLD->NewComp<GCameraComp>(std::string("CameraComp"));
        AttachComp(this, FirstPersonCameraComp);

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
        ControllerComp->Initialize(FirstPersonCameraComp, PhysicalComp, PlanetNavigationComp, ParticleEffect);
        ShapeComp->Initialize(PlayerRadius, false, Color, false);
        PlayerArmComp->Initialize(FirstPersonCameraComp, PlanetNavigationComp);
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

};
