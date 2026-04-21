#include "Player.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APlayer::Begin()
    {
        AActor::Begin();

        CameraComp = GAMEWORLD->NewComp<GCameraComp>(std::string("CameraComp"));
        AttachComp(this, CameraComp);

        ParticleEffect = GAMEWORLD->SpawnActor<AParticleEffect>("ParticleEffect", this, GetGlobalTransformData().Position, GetGlobalTransformData().Rotation);

        PhysicalComp = GAMEWORLD->NewComp<GPlayerPhysicalComp>(std::string("PlayerPhysicalComp"));
        AttachComp(this, PhysicalComp);

        ShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("PlayerShapeComp"));
        AttachComp(PhysicalComp, ShapeComp);
        PhysicalComp->AddShape(ShapeComp);

        PlanetNavigationComp = GAMEWORLD->NewComp<GPlanetNavigationComp>(std::string("PlanetNavigationComp"));
        AttachComp(this, PlanetNavigationComp);

        InputComp = GAMEWORLD->NewComp<GPlayerInputComp>(std::string("PlayerInputComp"));
        AttachComp(this, InputComp);

        PlayerBuildingArmComp = GAMEWORLD->NewComp<GPlayerBuildingArmComp>(std::string("PlayerBuildingArmComp"));
        AttachComp(this, PlayerBuildingArmComp);

        PlayerTurretArmComp = GAMEWORLD->NewComp<GPlayerTurretArmComp>(std::string("PlayerBuildingArmComp"));
        AttachComp(this, PlayerTurretArmComp);
    }
    void APlayer::Initialize(std::string GameName, float Mass, math::MVector3 Velocity, float PlayerRadius, math::MVector3 Color)
    {
        SetGameName(GameName);
        PhysicalComp->Initialize(Mass, Velocity);
        ShapeComp->Initialize(PlayerRadius, true, Color, true);
        PlanetNavigationComp->Initialize(PhysicalComp, PlayerRadius);
        InputComp->Initialize(CameraComp, PhysicalComp, PlanetNavigationComp, ParticleEffect);
        PlayerBuildingArmComp->Initialize(CameraComp);
        PlayerTurretArmComp->Initialize(CameraComp);
    }

    void APlayer::Destroy()
    {
        AActor::Destroy();
    }

    void APlayer::Update(float deltaTime)
    {
        AActor::Update(deltaTime);

        HandleSnapToTurretTrack();
        HandlePlanetStore();
        

        debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Player_%s has Money_%d", this->GetCharName(), Money);

        math::MTransformData GTransformData = GetGlobalTransformData();
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s GPosition: (%.2f, %.2f, %.2f)", this->GetCharName(), GTransformData.Position.X, GTransformData.Position.Y, GTransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s GRotation: (%.2f, %.2f, %.2f)", this->GetCharName(), math::MQuaternion::ToEuler(GTransformData.Rotation).X, math::MQuaternion::ToEuler(GTransformData.Rotation).Y, math::MQuaternion::ToEuler(GTransformData.Rotation).Z);

        math::MTransformData LTransformData = GetLocalTransformData();
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LPosition: (%.2f, %.2f, %.2f)", this->GetCharName(), LTransformData.Position.X, LTransformData.Position.Y, LTransformData.Position.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s LRotation: (%.2f, %.2f, %.2f)", this->GetCharName(), math::MQuaternion::ToEuler(LTransformData.Rotation).X, math::MQuaternion::ToEuler(LTransformData.Rotation).Y, math::MQuaternion::ToEuler(LTransformData.Rotation).Z);

        math::MTransformData CTransformData = GetActiveCamera()->GetGlobalTransformData();
        math::MVector3 CtoPRotation1 = math::MQuaternion::ToEuler(CTransformData.Rotation) - math::MQuaternion::ToEuler(GTransformData.Rotation);
        math::MVector3 CtoPRotation2 = math::MQuaternion::ToEuler(GTransformData.Rotation * CTransformData.Rotation);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s CtoPRotation1: (%.2f, %.2f, %.2f)", this->GetCharName(), CtoPRotation1.X, CtoPRotation1.Y, CtoPRotation1.Z);
        debug::Output(debug::EOutputType::ToScreenFrameLife_A, "%20s CtoPRotation2: (%.2f, %.2f, %.2f)", this->GetCharName(), CtoPRotation2.X, CtoPRotation2.Y, CtoPRotation2.Z);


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
    }

    void APlayer::SetInputType(EGameInputType GameInputType)
    {
        InputComp->SetInputType(GameInputType);
        GetActiveCamera()->SetCameraInputType(GameInputType);
    }

    void APlayer::SetCameraType(EGameCameraType GameCameraType)
    {
        GetActiveCamera()->SetCameraType(GameCameraType);
    }

    GCameraComp* APlayer::GetActiveCamera()
    {
        return CameraComp;
    }

    void APlayer::AddPlanetStore(APlanetStore* PlanetStore)
    {
        PlanetStores.push_back(PlanetStore);
    }

    void APlayer::SetGameEntityData(FGameEntityData GameEntityData)
    {
        this->GameEntityData = GameEntityData;
        PhysicalComp->SetBaseHealth(GameEntityData.Health);
        PhysicalComp->SetHealth(GameEntityData.Health);
        PhysicalComp->SetDamage(GameEntityData.Damage);
        PhysicalComp->SetReward(GameEntityData.Reward);
    }
    void APlayer::HandleSnapToTurretTrack()
    {
        HandleShouldToggleSnapToTurretTrackInput();

        if (bShouldToggleSnapToTurretTrack)
        {
            if (!bIsSnapToTurretTrack)
            {
                bIsSnapToTurretTrack = PlanetNavigationComp->AttemptSnapToTurretTrack();

                if (bIsSnapToTurretTrack)
                {
                    CameraComp->SetTurretTrackRenderData(
                        PlanetNavigationComp->GetTurretTrackAxis(),
                        math::MVector3::ForwardVector(),
                        ((AActor*)(PlanetNavigationComp->GetEmbarkedPlanetPhysicalComp()->GetActorRoot()))->GetGlobalTransformData().Position);
                    
                    CameraComp->SetIsSnapToTurretTrack(bIsSnapToTurretTrack);

                    PlayerTurretArmComp->SetIsOnTrack(bIsSnapToTurretTrack);

                    bShouldToggleSnapToTurretTrack = false;
                }
            }
            else
            {
                PlanetNavigationComp->ReleaseTurretTrack();

                bIsSnapToTurretTrack = false;

                CameraComp->SetIsSnapToTurretTrack(bIsSnapToTurretTrack);
                CameraComp->ResetTurretTrackRenderData();

                PlayerTurretArmComp->SetIsOnTrack(bIsSnapToTurretTrack);

                bShouldToggleSnapToTurretTrack = false;
            }
        }
    }
    void APlayer::HandleShouldToggleSnapToTurretTrackInput()
    {

        if (!bIsToggleSnapToTurretTrackPressed &&
            App::GetController().CheckButton(App::BTN_Y))
        {
            bIsToggleSnapToTurretTrackPressed = true;
            bShouldToggleSnapToTurretTrack = true;
        }
        else if (bIsToggleSnapToTurretTrackPressed &&
            !App::GetController().CheckButton(App::BTN_Y))
        {
            bIsToggleSnapToTurretTrackPressed = false;
            bShouldToggleSnapToTurretTrack = false;

        }
    }
    void APlayer::HandlePlanetStore()
    {
        for (APlanetStore* PlanetStore : PlanetStores)
        {


            if (!PlanetStore->GetIsTurretPurchased()) continue;

            PlayerBuildingArmComp->TakeTurretFrame(PlanetStore->CollectPurchase());
        }
    }
};
