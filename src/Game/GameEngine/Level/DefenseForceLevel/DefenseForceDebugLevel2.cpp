#include "DefenseForceDebugLevel2.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Comp/UI/Overlay/UIGolfNavOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIGolfMenuOverlayComp.h"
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
    void GDefenseForceDebugLevel2::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;

        ABrownDefenseForcePlanet* BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 1, 50, math::MVector3(0, 0, 1));


        // Bluey
        BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(5.0f, 2.0f, 0.0f));
        // Shotgun
        // Spray
        // Laser

        // Pink
        BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster, math::MVector3(20.0f, 14.0f, 1.0f));
        // Wall Turrets
        // Canon 



        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10.0f, 0, 90.0f), math::MQuaternion::Identity());
        GolfBall->Initialize(math::MVector3::ZeroVector());

        AGolfHole* GolfHole = GAMEWORLD->SpawnActor<AGolfHole>(std::string("GolfHole"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
        GolfHole->Initialize(GolfBall, SpherePlanet2, math::MVector3::ZeroVector());

        AWheatley* Wheatley = BuildWheatley(GameData, GolfHole);

        Wheatley->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BrownDefenseForcePlanet);

        APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
        PlanetStore->Initialize(Wheatley->GetName(), BrownDefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);
        Wheatley->AddPlanetStore(PlanetStore);

        GUIGolfNavOverlayComp* UIGolfNavOverlayComp = GAMEWORLD->NewComp<GUIGolfNavOverlayComp>("GolfNavOverlayComp");
        UIGolfNavOverlayComp->Initialize(Wheatley);
        UIPassiveOverlayComp = UIGolfNavOverlayComp;

        GUIGolfMenuOverlayComp* UIGolfMenuOverlayComp = GAMEWORLD->NewComp<GUIGolfMenuOverlayComp>("UIGolfMenuOverlayComp");
        UIGolfMenuOverlayComp->Initialize(
            Wheatley,
            LevelSelectButtonCompMap[EGameLevelType::TitleMenu],
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse1]
        );
        UIInteractiveOverlayComp = UIGolfMenuOverlayComp;
    }
}
