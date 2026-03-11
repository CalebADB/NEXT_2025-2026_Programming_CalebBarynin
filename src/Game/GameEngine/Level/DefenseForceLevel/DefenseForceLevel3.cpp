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
        GGameLevel::Initialize(GameData);

        bIsDefenseForceLevel = true;

        PurpleDefenseForcePlanet = GAMEWORLD->SpawnActor<APurpleDefenseForcePlanet>(std::string("PurpleDefenseForcePlanet"), GAMEWORLD, math::MVector3(0.0f, 1.0f, 30.0f), math::MQuaternion::Identity());
        PurpleDefenseForcePlanet->Initialize();

        BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("BrownDefenseForcePlanet"), GAMEWORLD, math::MVector3(30.0f, 25.0f, 70.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(PurpleDefenseForcePlanet);

        GUIDefenseForceNavOverlayComp* UIDefenseForceNavOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceNavOverlayComp>("DefenseForceNavOverlayComp");
        UIDefenseForceNavOverlayComp->Initialize(MrBluey, this);
        UIPassiveOverlayComp = UIDefenseForceNavOverlayComp;

        UIDefenseForceNavOverlayComp->AddPlanetInfoComp(PurpleDefenseForcePlanet);
        UIDefenseForceNavOverlayComp->AddPlanetInfoComp(BrownDefenseForcePlanet);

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
