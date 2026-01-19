#include "GameLevel.h"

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
    void GGameLevel::Begin()
    {
        GObject::Begin();

        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::Debug1, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::Debug2, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::Debug3, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::TitleMenu, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::StoreMenu, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::Debug1, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse1, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse2, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse3, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse4, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse5, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::GolfCourse6, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForce1, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForce2, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForce3, nullptr));
    }

    void GGameLevel::Initialize(GGameData* GameData)
    {
    }

    void GGameLevel::Destroy()
    {
        if (UIInteractiveOverlayComp != nullptr)
        {
            UIInteractiveOverlayComp->Destroy();
        }
        if (UIPassiveOverlayComp != nullptr)
        {
            UIPassiveOverlayComp->Destroy();
        }

        GObject::Destroy();
    }

    void GGameLevel::BuildDefaultPlayer()
    {
        Player = GAMEWORLD->SpawnActor<APlayer>(std::string("Player"), GAMEWORLD, math::MVector3(10, 10, 10), math::MQuaternion::FromEuler(math::MVector3(0, -math::M_PI / 2, 0)));
        Player->Initialize(1.0f, math::MVector3(0.0f, 0.0, 0), 1, math::MVector3(0, 0, 0));
    }

    AWheatley* GGameLevel::BuildWheatley(GGameData* GameData, AGolfHole* GolfHole)
    {
        AWheatley* Wheatley = GAMEWORLD->SpawnActor<AWheatley>(std::string("Wheatley"), GAMEWORLD, math::MVector3(0, 0, 0), math::MQuaternion::Identity());
        Wheatley->Initialize(
            GameData,
            GolfRuleData,
            GolfHole,
            1.0f, math::MVector3(0, 0.0f, 0), math::MVector3::GetColorDarkGold()
        );
        Player = Wheatley;

        return Wheatley;
    }

    AMrBluey* GGameLevel::BuildMrBluey(GGameData* GameData, math::MVector3 Position)
    {
        AMrBluey* MrBluey = GAMEWORLD->SpawnActor<AMrBluey>(std::string("MrBluey"), GAMEWORLD, Position, math::MQuaternion::Identity());
        MrBluey->Initialize(
            GameData,
            GolfRuleData,
            GolfHole,
            1.0f, math::MVector3(0, 0.0f, 0), math::MVector3::GetColorDarkGold()
        );
        Player = MrBluey;

        return MrBluey;
    }


    APlayer* GGameLevel::GetPlayer()
    {
        if (Player == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: GameLevel_%s has player nullptr", this->GetCharName());
        }

        return Player;
    }

    bool GGameLevel::GetShouldDisplayWinScreen()
    {
        if (!bIsGolfLevel)
        {
            return false;
        }

        AWheatley* Wheatley = (AWheatley*)Player;

        if (Wheatley == nullptr)
        {
            return false;
        }

        if (bIsDefenseForceLevelFinished)
        {
            return false;
        }

        if (Wheatley->GetIsGameWon())
        {
            bIsDefenseForceLevelFinished = true;
        }

        return Wheatley->GetIsGameWon();
    }

    void GDebug1GameLevel::Initialize(GGameData* GameData)
	{
        bIsGolfLevel = true;

        BuildDefaultPlayer();

		ATimeContainerProp* Prop1 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp1"), GAMEWORLD, math::MVector3(11.0, -3.0, 10), math::MQuaternion::Identity());
        Prop1->Initialize(2.222f, math::MVector3(3, 2, 9), 2, math::MVector3(1, 1, 0));

		ATimeContainerProp* Prop2 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp2"), GAMEWORLD, math::MVector3(61.0, -3.0, 0.0), math::MQuaternion::Identity());
        Prop2->Initialize(2.222f, math::MVector3(3, 2, 9), 2, math::MVector3(1, 1, 0));

        
		ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0, 0, 10.0f), math::MQuaternion::Identity());
		SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 4, 10, 24, math::MVector3(0, 0, 1));

		ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(40.0, -3.0, 0.0), math::MQuaternion::Identity());
		SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 4, 10, 24, math::MVector3(0, 0, 1));
	}

	void GDebug2GameLevel::Initialize(GGameData* GameData)
	{
        bIsGolfLevel = true;

        AWheatley* Wheatley = BuildWheatley(GameData, nullptr);

        GUIGolfNavOverlayComp* UIGolfNavOverlayComp = GAMEWORLD->NewComp<GUIGolfNavOverlayComp>("GolfNavOverlayComp");
        UIGolfNavOverlayComp->Initialize(Wheatley);
        UIPassiveOverlayComp = UIGolfNavOverlayComp;

        GUIDebugOverlayComp* UIDebugOverlayComp = GAMEWORLD->NewComp<GUIDebugOverlayComp>("DebugOverlayComp");
        UIDebugOverlayComp->Initialize();
        UIInteractiveOverlayComp = UIDebugOverlayComp;            
    }

	void GDebug3GameLevel::Initialize(GGameData* GameData)
	{
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::FromEuler(math::MVector3(0.0f, 0, 20.0f)));
        SpherePlanet1->Initialize(1.0f, math::MVector3(0, 0.0, 0), 11, 0, 50, math::MVector3(0, 0, 1));

        AWheatley* Wheatley = BuildWheatley(GameData, nullptr);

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
        {
            //GAMEWORLD->SpawnActor<AEssentialShape>(std::string("Shape1"), this, math::MVector3(0.0, 0.0, 0.0), math::MQuaternion::Identity())->SetEssentialShapeType(EEssentialShapeType::Cube, false);
            //GAMEWORLD->SpawnActor<AEssentialShape>(std::string("Shape2"), this, math::MVector3(4.0, 0.0, 0.0), math::MQuaternion::Identity())->SetEssentialShapeType(EEssentialShapeType::Sphere, true);
            //GAMEWORLD->SpawnActor<AEssentialShape>(std::string("Shape3"), this, math::MVector3(0.0, 0.0, 4.0), math::MQuaternion::Identity())->SetEssentialShapeType(EEssentialShapeType::Teapot, false);
            //GAMEWORLD->SpawnActor<AEssentialShape>(std::string("Shape4"), this, math::MVector3(-4.0, 0.0, 0.0), math::MQuaternion::Identity())->SetEssentialShapeType(EEssentialShapeType::Torus, false);
            //GAMEWORLD->SpawnActor<AEssentialShape>(std::string("Shape5"), this, math::MVector3(0.0, 0.0, -4.0), math::MQuaternion::Identity())->SetEssentialShapeType(EEssentialShapeType::Cone, false);

            //Prop1 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp1"), this, math::MVector3(5.0f, 0, 15.0f), math::MQuaternion::Identity());
            //Prop1->Initialize(2.222f, math::MVector3(-10.0f, 0, 0), 3, math::MVector3(1, 1, 0));

            //Prop2 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp2"), this, math::MVector3(5.0f, 0, 5.0f), math::MQuaternion::Identity());
            //Prop2->Initialize(4.222f, math::MVector3(0, 0, -10.0f), 2, math::MVector3(0, 1, 1));

            //Prop1 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp1"), this, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
            //Prop1->Initialize(2.222f, math::MVector3(1.0f, 0, 0), 2, math::MVector3(1, 1, 0));

            //Prop2 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp2"), this, math::MVector3(-10.0f, 0, 0.0f), math::MQuaternion::Identity());
            //Prop2->Initialize(2.222f, math::MVector3(1.0f, 0, 0), 2, math::MVector3(0, 1, 1));

            //Prop3 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp3"), this, math::MVector3(-10.0f, 0, 10.0f), math::MQuaternion::Identity());
            //Prop3->Initialize(2.222f, math::MVector3::ZeroVector(), math::MVector3(1.0f, 0, 0), 2, math::MVector3(0, 1, 0));

            //Prop4 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp4"), this, math::MVector3(14.0f, 0, 10.0f), math::MQuaternion::Identity());
            //Prop4->Initialize(2.222f, math::MVector3::ZeroVector(), math::MVector3(1.0f, 0, 0), 2, math::MVector3(1, 0, 1));

            //SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), this, math::MVector3(0, 0, 10.0f), math::MQuaternion::Identity());
            //SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 4, 10, 24, math::MVector3(0, 0, 1));

            //Prop1 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp1"), this, math::MVector3(11.0, -3.0, 10), math::MQuaternion::Identity());
            //Prop1->Initialize(2.222f, math::MVector3::ZeroVector(), math::MVector3(3, 2, 9), 2, math::MVector3(1, 1, 0));

            //SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), this, math::MVector3(40.0, -3.0, 0.0), math::MQuaternion::Identity());
            //SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), math::MVector3::ZeroVector(), 4, 10, 24, math::MVector3(0, 0, 1));

            //Prop2 = GAMEWORLD->SpawnActor<ATimeContainerProp>(std::string("TimeContainerProp2"), this, math::MVector3(61.0, -3.0, 0.0), math::MQuaternion::Identity());
            //Prop2->Initialize(2.222f, math::MVector3::ZeroVector(), math::MVector3(3, 2, 9), 2, math::MVector3(1, 1, 0));

            //SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), this, math::MVector3(-50.0, 0.0, 10.0), math::MQuaternion::Identity());
            //SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 4, 10, 24, math::MVector3(0, 0, 1));
        }
    }

    void GTitleMenuGameLevel::Initialize(GGameData* GameData)
    {
        AWheatley* Wheatley = BuildWheatley(GameData, nullptr);

        GUITitleMenuOverlayComp* UITitleMenuOverlayComp = GAMEWORLD->NewComp<GUITitleMenuOverlayComp>("UITitleMenuOverlayComp");

        UITitleMenuOverlayComp->Initialize(
            Wheatley,
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse1],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse2],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse3],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse4],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse5],
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse6],
            GameData->GolfCourse1Reward,
            GameData->GolfCourse2Reward,
            GameData->GolfCourse3Reward,
            GameData->GolfCourse4Reward,
            GameData->GolfCourse5Reward,
            GameData->GolfCourse6Reward,
            GameData->Wheatley.GolfCoursesUnlocked
            );
        UIInteractiveOverlayComp = UITitleMenuOverlayComp;
    }

    void GStoreMenuGameLevel::Initialize(GGameData* GameData)
    {
        AWheatley* Wheatley = BuildWheatley(GameData, nullptr);

        GUIStoreMenuOverlayComp* UIStoreMenuOverlayComp = GAMEWORLD->NewComp<GUIStoreMenuOverlayComp>("StoreMenuOverlayComp");
        UIStoreMenuOverlayComp->Initialize(Wheatley, LevelSelectButtonCompMap[EGameLevelType::TitleMenu], GameData);
        UIInteractiveOverlayComp = UIStoreMenuOverlayComp;
    }

    void GGolfCourse1GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;
        

        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 4, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 4, 50, math::MVector3(0, 0, 1));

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
    void GGolfCourse2GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 5, 50, math::MVector3(0, 0, 1));


        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10, 0, 20.0f), math::MQuaternion::Identity());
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
    
    void GGolfCourse3GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(
            std::string("SpherePlanet1"), GAMEWORLD,
            math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(
            1.0f, math::MVector3::ZeroVector(),
            7, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(
            std::string("SpherePlanet2"), GAMEWORLD,
            math::MVector3(30.0f, 10.0, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(
            1.0f, math::MVector3::ZeroVector(),
            5, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet3 = GAMEWORLD->SpawnActor<ASpherePlanet>(
            std::string("SpherePlanet3"), GAMEWORLD,
            math::MVector3(0.0f, 20.0, 160.0f), math::MQuaternion::Identity());
        SpherePlanet3->Initialize(
            1.0f, math::MVector3::ZeroVector(),
            15, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet4 = GAMEWORLD->SpawnActor<ASpherePlanet>(
            std::string("SpherePlanet4"), GAMEWORLD,
            math::MVector3(-20.0f, 10.0, 220.0f), math::MQuaternion::Identity());
        SpherePlanet4->Initialize(
            1.0f, math::MVector3::ZeroVector(),
            10, 5, 50, math::MVector3(0, 0, 1));

        AOrbitingSpherePlanet* OrbitingSpherePlanet1 = GAMEWORLD->SpawnActor<AOrbitingSpherePlanet>(
            std::string("OrbitingSpherePlanet1"), GAMEWORLD,
            math::MVector3(-20.0f, 0.0, 190.0f), math::MQuaternion::Identity());
        OrbitingSpherePlanet1->Initialize(
            5, 5, 50, math::MVector3(0, 0, 1),
            30, 0.1f, 0, math::MVector3(1, 0, 1));
        SpherePlanet4->AttachActor(OrbitingSpherePlanet1);


        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10, 0, 20.0f), math::MQuaternion::Identity());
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
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse2]
        );
        UIInteractiveOverlayComp = UIGolfMenuOverlayComp;
    }    
    
    void GGolfCourse4GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 5, 50, math::MVector3(0, 0, 1));


        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10, 0, 20.0f), math::MQuaternion::Identity());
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
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse4]
        );
        UIInteractiveOverlayComp = UIGolfMenuOverlayComp;
    }    

    void GGolfCourse5GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 5, 50, math::MVector3(0, 0, 1));


        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10, 0, 20.0f), math::MQuaternion::Identity());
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
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse5]
        );
        UIInteractiveOverlayComp = UIGolfMenuOverlayComp;
    }    
    
    void GGolfCourse6GameLevel::Initialize(GGameData* GameData)
    {
        bIsGolfLevel = true;
        GolfRuleData.Par = 2;
        GolfRuleData.GoalTime = 30.0f;


        ASpherePlanet* SpherePlanet1 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0, 20.0f), math::MQuaternion::Identity());
        SpherePlanet1->Initialize(1.0f, math::MVector3::ZeroVector(), 7, 5, 50, math::MVector3(0, 0, 1));

        ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0, 90.0f), math::MQuaternion::Identity());
        SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 5, 50, math::MVector3(0, 0, 1));


        AGolfBall* GolfBall = GAMEWORLD->SpawnActor<AGolfBall>(std::string("GolfBall"), GAMEWORLD, math::MVector3(-10, 0, 20.0f), math::MQuaternion::Identity());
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
            LevelSelectButtonCompMap[EGameLevelType::GolfCourse6]
        );
        UIInteractiveOverlayComp = UIGolfMenuOverlayComp;
    }
}
