#include "DefenseForceDebugLevel2.h"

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
    void GDefenseForceDebugLevel2::Initialize(GGameData* GameData)
    {
        bIsDefenseForceLevel = true;
        DefenseForceRuleData.Par = 2;
        DefenseForceRuleData.GoalTime = 30.0f;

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


        APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());

        PlanetStore->Initialize(MrBluey->GetName(), BrownDefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);
        MrBluey->AddPlanetStore(PlanetStore);

        GUIDefenseForceNavOverlayComp* UIDefenseForceNavOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceNavOverlayComp>("DefenseForceNavOverlayComp");
        UIDefenseForceNavOverlayComp->Initialize(MrBluey);
        UIPassiveOverlayComp = UIDefenseForceNavOverlayComp;

        GUIDefenseForceMenuOverlayComp* UIDefenseForceMenuOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceMenuOverlayComp>("UIDefenseForceMenuOverlayComp");
        UIDefenseForceMenuOverlayComp->Initialize(
            MrBluey,
            LevelSelectButtonCompMap[EGameLevelType::TitleMenu],
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel1]
        );
        UIInteractiveOverlayComp = UIDefenseForceMenuOverlayComp;
    }
}
