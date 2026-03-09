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

namespace ge
{
    void GDefenseForceDebugLevel1::Initialize(GGameData* GameData)
	{
        GGameLevel::Initialize(GameData);

        bIsDefenseForceLevel = true;

        BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 20.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();
        BrownDefenseForcePlanet->UnlockPlanet();


        //ASpherePlanet* SpherePlanet2 = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("SpherePlanet2"), GAMEWORLD, math::MVector3(10.0f, 0.0f, 90.0f), math::MQuaternion::Identity());
        //SpherePlanet2->Initialize(1.0f, math::MVector3::ZeroVector(), 10, 1, 50, math::MVector3(0, 0, 1));

        //ADebugProp* DebugProp = GAMEWORLD->SpawnActor<ADebugProp>(std::string("DebugProp"), GAMEWORLD, math::MVector3(3.0f, 0.0f, 10.0f), math::MQuaternion::Identity());
        //DebugProp->Initialize();

        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(2.5f, 5.3f, 0.6f), 0.0f, 0.0f);
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(-1.0f, 3.0f, 1.2f));
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(-1.0f, -3.0f, 1.2f));

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());

        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BrownDefenseForcePlanet);

        GUIDefenseForceNavOverlayComp* UIDefenseForceNavOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceNavOverlayComp>("DefenseForceNavOverlayComp");
        UIDefenseForceNavOverlayComp->Initialize(MrBluey, this);
        UIPassiveOverlayComp = UIDefenseForceNavOverlayComp;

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

    void GDefenseForceDebugLevel1::InitializePhaseData()
    {
        GGameLevel::InitializePhaseData();

        FDefenseForcePhaseData DefenseForcePhaseData1;

        DefenseForcePhaseData1.PreceedingTime = 5.0f;
        DefenseForcePhaseData1.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData1.ProceedingTime = 5.0f;

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData1);


        FDefenseForcePhaseData DefenseForcePhaseData2;

        DefenseForcePhaseData2.PreceedingTime = 5.0f;
        DefenseForcePhaseData2.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::Timed);
        DefenseForcePhaseData2.AllottedTime = 10.0f;
        DefenseForcePhaseData2.ProceedingTime = 5.0f;

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData2);
    }

    void GDefenseForceDebugLevel1::BuildPhase()
    {
        GGameLevel::BuildPhase();

        switch (PhaseIdx)
        {
        case 0:
        {
            // Pink
            int PinkyBlasterTurretCount = 1;
            for (int Idx = 0; Idx < PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;
                if (Idx % 2) Radius = 25.0f;

                BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster,
                    math::MVector3::UpVector().GetRotatedBy(math::MQuaternion::FromAxisAngle(math::MVector3::ForwardVector(), Idx * (math::M_DEG360 / PinkyBlasterTurretCount))) * Radius,
                    10.0f, -45.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : BrownDefenseForcePlanet->TurretTrackComps)
            {
                for (FPinkyTurretTrackData PinkyTurretTrackData : TurretTrackComp->PinkyTurrets)
                {
                    DefenseForcePhaseDatas[PhaseIdx].MrPinkyTargetActors.push_back(PinkyTurretTrackData.Turret);
                    NumMrPinkyTargetActors++;
                }
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            break;
        }
        case 1:
        {
            // Pink
            int PinkyBlasterTurretCount = 3;
            for (int Idx = 0; Idx < PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;
                if (Idx % 2) Radius = 25.0f;

                BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster,
                    math::MVector3::UpVector().GetRotatedBy(math::MQuaternion::FromAxisAngle(math::MVector3::ForwardVector(), Idx * (math::M_DEG360 / PinkyBlasterTurretCount))) * Radius,
                    10.0f, -45.0f);
            }

            break;
        }
        }
    }

}
