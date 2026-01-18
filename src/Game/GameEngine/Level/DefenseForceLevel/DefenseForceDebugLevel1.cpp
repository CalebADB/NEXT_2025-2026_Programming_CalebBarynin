#include "DefenseForceDebugLevel1.h"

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

namespace ge
{
    void GDefenseForceDebugLevel1::Initialize(GGameData* GameData)
	{
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;

        ADefenseForcePlanet* DefenseForcePlanet = GAMEWORLD->SpawnActor<ADefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        DefenseForcePlanet->Initialize(1.0f, math::MVector3::ZeroVector(), 3, 1, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 1, 50, math::MVector3(0, 0, 1));

        ADebugProp* DebugProp = GAMEWORLD->SpawnActor<ADebugProp>(std::string("DebugProp"), GAMEWORLD, math::MVector3(3.0f, 0.0f, 10.0f), math::MQuaternion::Identity());
        DebugProp->Initialize();

        ABlueyBlasterTurret* BlueyBlasterTurret1 = GAMEWORLD->SpawnActor<ABlueyBlasterTurret>(std::string("BlueyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
        BlueyBlasterTurret1->Initialize();
        ABlueyBlasterTurret* BlueyBlasterTurret2 = GAMEWORLD->SpawnActor<ABlueyBlasterTurret>(std::string("BlueyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
        BlueyBlasterTurret2->Initialize();
        ABlueyBlasterTurret* BlueyBlasterTurret3 = GAMEWORLD->SpawnActor<ABlueyBlasterTurret>(std::string("BlueyBlasterTurret"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
        BlueyBlasterTurret3->Initialize();

        DefenseForcePlanet->GetTurretTrackComp()->AddBlueyTurret(BlueyBlasterTurret1, math::MVector3(1.0f, 2.0f, 1.2f));
        DefenseForcePlanet->GetTurretTrackComp()->AddBlueyTurret(BlueyBlasterTurret2, math::MVector3(-1.0f, 3.0f, 1.2f));
        DefenseForcePlanet->GetTurretTrackComp()->AddBlueyTurret(BlueyBlasterTurret3, math::MVector3(-1.0f, -3.0f, 1.2f));

        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10.0f, 0, 2000.0f), math::MQuaternion::Identity());
        GolfBall->Initialize(math::MVector3::ZeroVector());

        AGolfHole* GolfHole = GAMEWORLD->SpawnActor<AGolfHole>(std::string("GolfHole"), GAMEWORLD, math::MVector3::ZeroVector(), math::MQuaternion::Identity());
        GolfHole->Initialize(GolfBall, SpherePlanet2, math::MVector3::ZeroVector());

        AWheatley* Wheatley = BuildWheatley(GameData, GolfHole);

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
