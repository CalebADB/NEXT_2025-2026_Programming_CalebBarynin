#include "DefenseForceLevel1.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Comp/UI/Overlay/UIGolfNavOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIGolfMenuOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UITitleMenuOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIStoreMenuOverlayComp.h"

#include "GameEngine/Actor/Planet/SpherePlanet/OrbitingSpherePlanet.h"
#include "GameEngine/Actor/Prop/TimeContainerProp.h"
#include "GameEngine/Actor/Prop/DebugProp.h"

namespace ge
{
    void DefenseForceLevel1::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 1, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 1, 50, math::MVector3(0, 0, 1));

        ADebugProp* DebugProp = GAMEWORLD->SpawnActor<ADebugProp>(std::string("DebugProp"), GAMEWORLD, math::MVector3(3.0f, 0.0f, 10.0f), math::MQuaternion::Identity());
        DebugProp->Initialize();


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
