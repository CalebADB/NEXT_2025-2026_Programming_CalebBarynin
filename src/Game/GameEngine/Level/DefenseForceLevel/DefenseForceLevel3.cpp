#include "DefenseForceLevel3.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Comp/UI/Overlay/UIDefenseForceNavOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIDefenseForceMenuOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UITitleMenuOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIStoreMenuOverlayComp.h"

//Real includes
#include "GameEngine/Actor/Planet/SpherePlanet/OrbitingSpherePlanet.h"
#include "GameEngine/Actor/Prop/TimeContainerProp.h"
#include "GameEngine/Actor/Prop/DebugProp.h"

//Real includes
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Actor/Turret/BlueyBlasterTurret.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/DefenseForcePlanet.h"
#include "GameEngine/Actor/Planet/DefenseForcePlanet/BrownDefenseForcePlanet.h"
#include "GameEngine/Actor/Trigger/PlanetStore.h"
namespace ge
{
    void GDefenseForceLevel3::Initialize(GGameData* GameData)
    {
        bIsDefenseForceLevel = true;

        float SurfaceRadius = 19.0f;
        ADefenseForcePlanet* DefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 1.0f, 20.0f), math::MQuaternion::Identity());
        DefenseForcePlanet->Initialize("Brown Planet", 1.0f, math::MVector3::ZeroVector(), SurfaceRadius, 1, 50, math::MVector3::GetColorGold());

        GTurretTrackComp* TurretTrackComp1 = GAMEWORLD->NewComp<GTurretTrackComp>(std::string("TurretTrackComp"));
        DefenseForcePlanet->AttachComp(DefenseForcePlanet, TurretTrackComp1);
        TurretTrackComp1->Initialize(SurfaceRadius, math::MVector3::ForwardVector(), math::MVector3::GetColorGold());
        DefenseForcePlanet->TurretTrackComps.push_back(TurretTrackComp1);

        // Bluey
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(5.0f, 2.0f, 0.0f));
        // Shotgun
        // Spray
        // Laser

        // Pink
        int PinkyBlasterTurretCount = 9;
        for (int Idx = 0; Idx < PinkyBlasterTurretCount; Idx++)
        {
            float Radius = 50.0f;
            if (Idx % 2) Radius = 25.0f;
            if (Idx % 3) Radius = 35.0f;

            DefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster,
                math::MVector3::UpVector().GetRotatedBy(math::MQuaternion::FromAxisAngle(math::MVector3::ForwardVector(), Idx * (math::M_DEG360 / PinkyBlasterTurretCount))) * Radius,
                10.0f, -45.0f);
        }
        // Wall Turrets
        // Canon 


        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(DefenseForcePlanet);

        APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
        PlanetStore->Initialize(MrBluey->GetName(), DefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);
        MrBluey->AddPlanetStore(PlanetStore);

        GUIDefenseForceNavOverlayComp* UIDefenseForceNavOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceNavOverlayComp>("DefenseForceNavOverlayComp");
        UIDefenseForceNavOverlayComp->Initialize(MrBluey);
        UIPassiveOverlayComp = UIDefenseForceNavOverlayComp;

        GUIDefenseForceMenuOverlayComp* UIDefenseForceMenuOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceMenuOverlayComp>("UIDefenseForceMenuOverlayComp");
        UIDefenseForceMenuOverlayComp->Initialize(
            MrBluey,
            LevelSelectButtonCompMap[EGameLevelType::TitleMenu],
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel3]
        );
        UIInteractiveOverlayComp = UIDefenseForceMenuOverlayComp;
    }
}
