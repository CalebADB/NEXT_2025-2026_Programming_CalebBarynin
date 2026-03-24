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
        PurpleDefenseForcePlanet->SetGameEntityData(GameData->PurpleDefenseForcePlanetEntityData);

        BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("BrownDefenseForcePlanet"), GAMEWORLD, math::MVector3(30.0f, 25.0f, 70.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();
        BrownDefenseForcePlanet->SetGameEntityData(GameData->BrownDefenseForcePlanetEntityData);

        MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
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

    void GDefenseForceLevel3::InitializePhaseData()
    {
        GGameLevel::InitializePhaseData();

        FDefenseForcePhaseData DefenseForcePhaseData1;

        DefenseForcePhaseData1.PreceedingTime = 5.0f;
        DefenseForcePhaseData1.PreceedingBaseText = { "We must defend against Dr Pinky." };
        DefenseForcePhaseData1.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData1.ActiveBaseText = { "You can purchase turrets from the shop!" };
        DefenseForcePhaseData1.ProceedingTime = 4.0f;
        DefenseForcePhaseData1.ProceedingBaseText = { "Turret's are foundational to defending your planet" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData1);

        FDefenseForcePhaseData DefenseForcePhaseData2;

        DefenseForcePhaseData2.PreceedingTime = 8.0f;
        DefenseForcePhaseData2.PreceedingBaseText = { "Watch out! They're coming for the Emerald Planet" };
        DefenseForcePhaseData2.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData2.ActiveBaseText = { "Use melee and bullets to defend the Emerald Planet!" };
        DefenseForcePhaseData2.ProceedingTime = 5.0f;
        DefenseForcePhaseData2.ProceedingBaseText = { "Good Job!" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData2);

        FDefenseForcePhaseData DefenseForcePhaseData3;

        DefenseForcePhaseData3.PreceedingTime = 8.0f;
        DefenseForcePhaseData3.PreceedingBaseText = { "Here comes the big wave. Prepare your planets" };
        DefenseForcePhaseData3.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::Timed);
        DefenseForcePhaseData3.AllottedTime = 10.0f;
        DefenseForcePhaseData3.ActiveBaseText = { "Next wave coming in 10 seconds." };
        DefenseForcePhaseData3.ProceedingTime = 0.0f;
        DefenseForcePhaseData3.ProceedingBaseText = { "" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData3);

        FDefenseForcePhaseData DefenseForcePhaseData4;

        DefenseForcePhaseData4.PreceedingTime = 0.0f;
        DefenseForcePhaseData4.PreceedingBaseText = { "" };
        DefenseForcePhaseData4.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData4.ActiveBaseText = { "They're attacking the emerald planet" };
        DefenseForcePhaseData4.ProceedingTime = 5.0f;
        DefenseForcePhaseData4.ProceedingBaseText = { "Congrats! We have defended against the evil Dr Pinky!" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData4);

    }

    void GDefenseForceLevel3::BuildPhase()
    {
        GGameLevel::BuildPhase();

        switch (PhaseIdx)
        {
        case 0:
        {
            PurpleDefenseForcePlanet->UnlockPlanet();

            // Pink
            int Track0PinkyBlasterTurretCount = 3;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 40.0f;
                //if (Idx % 2) Radius = 25.0f;

                PurpleDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyBlaster, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    0.0f, -25.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : PurpleDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            if (Player == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Player_%s is nullptr");
                break;
            }

            AMrBluey* MrBluey = (AMrBluey*)Player;
            if (MrBluey == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Player_%s is not type AMrBluey");
                break;
            }

            APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
            PlanetStore->Initialize(Player->GetName(), PurpleDefenseForcePlanet->OrbitingPlanet, math::MVector3::BackwardVector(), 2.0f);

            MrBluey->AddPlanetStore(PlanetStore);

            break;
        }
        case 1:
        {
            BrownDefenseForcePlanet->UnlockPlanet();

            // Pink
            int Track0PinkyBlasterTurretCount = 2;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                BrownDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyShotgun, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : BrownDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BrownDefenseForcePlanet);

            break;
        }
        case 2:
        {
            // Pink
            int Track0PinkyBlasterTurretCount = 3;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                PurpleDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyShotgun, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int Track1PinkyBlasterTurretCount = 3;
            for (int Idx = 0; Idx < Track1PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                PurpleDefenseForcePlanet->PlaceTurret(1, ETurretType::PinkyShotgun, Radius,
                    Idx * (math::M_DEG360 / Track1PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : PurpleDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            break;
        }
        case 3:
        {
            // Pink
            int Track0PinkyBlasterTurretCount = 7;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                BrownDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyBlaster, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : PurpleDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            for (GTurretTrackComp* TurretTrackComp : BrownDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            break;
        }
        }
    }

    bool GDefenseForceLevel3::GetIsMrPinkyTargetsDestroyed()
    {
        bool bIsMrPinkyTargetsDestroyed = GGameLevel::GetIsMrPinkyTargetsDestroyed();

        DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = 0;

        const std::list<AActor*>& PurpleDefenseForcePlanetAttachedActors = PurpleDefenseForcePlanet->GetAttachedActors();

        for (AActor* AttachedActor : PurpleDefenseForcePlanetAttachedActors)
        {
            APinkyBlasterTurret* AttachedPinkyBlasterTurret = dynamic_cast<APinkyBlasterTurret*>(AttachedActor);
            if (AttachedPinkyBlasterTurret != nullptr)
            {
                DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors++;
            }

            APinkyShotgunTurret* AttachedPinkyShotgunTurret = dynamic_cast<APinkyShotgunTurret*>(AttachedActor);
            if (AttachedPinkyShotgunTurret != nullptr)
            {
                DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors++;
                continue;
            }
        }

        const std::list<AActor*>& BrownDefenseForcePlanetAttachedActors = BrownDefenseForcePlanet->GetAttachedActors();

        for (AActor* AttachedActor : BrownDefenseForcePlanetAttachedActors)
        {
            APinkyBlasterTurret* AttachedPinkyBlasterTurret = dynamic_cast<APinkyBlasterTurret*>(AttachedActor);
            if (AttachedPinkyBlasterTurret != nullptr)
            {
                DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors++;
                continue;
            }

            APinkyShotgunTurret* AttachedPinkyShotgunTurret = dynamic_cast<APinkyShotgunTurret*>(AttachedActor);
            if (AttachedPinkyShotgunTurret != nullptr)
            {
                DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors++;
                continue;
            }
        }

        debug::Output(debug::EOutputType::ToScreenFrameLife_C, "PhaseEndType: MrPinkyTargetsDestroyed: %d/%d", DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors, DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors);

        if (0 >= DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors)
        {
            return true;
        }

        return false;
    }
}
