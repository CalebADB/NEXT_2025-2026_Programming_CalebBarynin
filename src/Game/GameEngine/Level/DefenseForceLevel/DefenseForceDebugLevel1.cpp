#include "DefenseForceDebugLevel1.h"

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

namespace ge
{
    void GDefenseForceDebugLevel1::Initialize(GGameData* GameData)
	{
        bIsDefenseForceLevel = true;
        DefenseForceRuleData.Par = 2;
        DefenseForceRuleData.GoalTime = 30.0f;

        ABrownDefenseForcePlanet* BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 1, 50, math::MVector3(0, 0, 1));

        //ADebugProp* DebugProp = GAMEWORLD->SpawnActor<ADebugProp>(std::string("DebugProp"), GAMEWORLD, math::MVector3(3.0f, 0.0f, 10.0f), math::MQuaternion::Identity());
        //DebugProp->Initialize();

        BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(2.5f, 5.3f, 0.6f), 0.0f, 0.0f);
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(-1.0f, 3.0f, 1.2f));
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(-1.0f, -3.0f, 1.2f));

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());

        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BrownDefenseForcePlanet);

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
