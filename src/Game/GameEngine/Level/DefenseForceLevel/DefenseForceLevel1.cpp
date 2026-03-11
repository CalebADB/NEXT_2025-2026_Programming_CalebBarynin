#include "DefenseForceLevel1.h"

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
    void GDefenseForceLevel1::Initialize(GGameData* GameData)
    {
        GGameLevel::Initialize(GameData);

        bIsDefenseForceLevel = true;

        BlueDefenseForcePlanet = GAMEWORLD->SpawnActor<ABlueDefenseForcePlanet>(std::string("BlueDefenseForcePlanet"), GAMEWORLD, math::MVector3(0.0f, 1.0f, 20.0f), math::MQuaternion::Identity());
        BlueDefenseForcePlanet->Initialize();

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BlueDefenseForcePlanet);

        GUIDefenseForceNavOverlayComp* UIDefenseForceNavOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceNavOverlayComp>("DefenseForceNavOverlayComp");
        UIDefenseForceNavOverlayComp->Initialize(MrBluey, this);
        UIPassiveOverlayComp = UIDefenseForceNavOverlayComp;

        UIDefenseForceNavOverlayComp->AddPlanetInfoComp(BlueDefenseForcePlanet);

        GUIDefenseForceMenuOverlayComp* UIDefenseForceMenuOverlayComp = GAMEWORLD->NewComp<GUIDefenseForceMenuOverlayComp>("UIDefenseForceMenuOverlayComp");
        UIDefenseForceMenuOverlayComp->Initialize(
            MrBluey,
            LevelSelectButtonCompMap[EGameLevelType::TitleMenu],
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel1]
        );
        UIInteractiveOverlayComp = UIDefenseForceMenuOverlayComp;
    }

    void GDefenseForceLevel1::InitializePhaseData()
    {
        GGameLevel::InitializePhaseData();

        FDefenseForcePhaseData DefenseForcePhaseData1;

        DefenseForcePhaseData1.PreceedingTime = 5.0f;
        DefenseForcePhaseData1.PreceedingBaseText = { "We must defend against Dr Pinky." };
        DefenseForcePhaseData1.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData1.ActiveBaseText = { "Bounce into the turrets to destroy them!" };
        DefenseForcePhaseData1.ProceedingTime = 4.0f;
        DefenseForcePhaseData1.ProceedingBaseText = { "Good Job!" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData1);

        FDefenseForcePhaseData DefenseForcePhaseData2;

        DefenseForcePhaseData2.PreceedingTime = 8.0f;
        DefenseForcePhaseData2.PreceedingBaseText = { "Turret's can be purchased from the shop." };
        DefenseForcePhaseData2.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::Timed);
        DefenseForcePhaseData2.AllottedTime = 10.0f;
        DefenseForcePhaseData2.ActiveBaseText = { "Find the turret shop on the planet" };
        DefenseForcePhaseData2.ProceedingTime = 5.0f;
        DefenseForcePhaseData2.ProceedingBaseText = { "Turret's are foundational to defending your planet" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData2);

        FDefenseForcePhaseData DefenseForcePhaseData3;

        DefenseForcePhaseData3.PreceedingTime = 2.0f;
        DefenseForcePhaseData3.PreceedingBaseText = { "Round 2!" };
        DefenseForcePhaseData3.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed);
        DefenseForcePhaseData3.ActiveBaseText = { "Turrets are placed on the track with the square button" };
        DefenseForcePhaseData3.ProceedingTime = 5.0f;
        DefenseForcePhaseData3.ProceedingBaseText = { "Toggle firing with the Circle button" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData3);

        FDefenseForcePhaseData DefenseForcePhaseData4;

        DefenseForcePhaseData4.PreceedingTime = 2.0f;
        DefenseForcePhaseData4.PreceedingBaseText = { "Round 3!" };
        DefenseForcePhaseData4.PhaseEndTypes.push_back(EDefenseForcePhaseEndType::Timed);
        DefenseForcePhaseData4.AllottedTime = 60.0f;
        DefenseForcePhaseData4.ActiveBaseText = { "You got this" };
        DefenseForcePhaseData4.ProceedingTime = 120.0f;
        DefenseForcePhaseData4.ProceedingBaseText = { "I wish I had made a win screen before coming here" };

        DefenseForcePhaseDatas.push_back(DefenseForcePhaseData4);
    }

    void GDefenseForceLevel1::BuildPhase()
    {
        GGameLevel::BuildPhase();

        switch (PhaseIdx)
        {
        case 0:
        {
            BlueDefenseForcePlanet->UnlockPlanet();

            // Pink
            int Track0PinkyBlasterTurretCount = 2;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                BlueDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyBlaster, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : BlueDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            break;
        }
        case 1:
        {
            APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
            PlanetStore->Initialize(Player->GetName(), BlueDefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);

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

            MrBluey->AddPlanetStore(PlanetStore);

            break;
        }
        case 2:
        {
            // Pink
            int Track0PinkyBlasterTurretCount = 3;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;

                BlueDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyBlaster, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : BlueDefenseForcePlanet->TurretTrackComps)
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
            int Track0PinkyBlasterTurretCount = 6;
            for (int Idx = 0; Idx < Track0PinkyBlasterTurretCount; Idx++)
            {
                float Radius = 20.0f;
                if (Idx % 2) Radius = 25.0f;

                BlueDefenseForcePlanet->PlaceTurret(0, ETurretType::PinkyBlaster, Radius,
                    Idx * (math::M_DEG360 / Track0PinkyBlasterTurretCount),
                    10.0f, -35.0f);
            }

            int NumMrPinkyTargetActors = 0;
            for (GTurretTrackComp* TurretTrackComp : BlueDefenseForcePlanet->TurretTrackComps)
            {
                NumMrPinkyTargetActors += TurretTrackComp->PinkyTurrets.size();
            }

            DefenseForcePhaseDatas[PhaseIdx].NumMrPinkyTargetActors = NumMrPinkyTargetActors;
            DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = NumMrPinkyTargetActors;

            break;
        }
        }
    }

    bool GDefenseForceLevel1::GetIsMrPinkyTargetsDestroyed()
    {
        bool bIsMrPinkyTargetsDestroyed = GGameLevel::GetIsMrPinkyTargetsDestroyed();

        DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors = 0;

        const std::list<AActor*>& BlueDefenseForcePlanetAttachedActors = BlueDefenseForcePlanet->GetAttachedActors();

        for (AActor* AttachedActor : BlueDefenseForcePlanetAttachedActors)
        {
            APinkyBlasterTurret* AttachedPinkyBlasterTurret = dynamic_cast<APinkyBlasterTurret*>(AttachedActor);

            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Potential AttachedPinkyBlasterTurret: AttachedActor_%s", AttachedActor->GetCharName());

            if (AttachedPinkyBlasterTurret != nullptr)
            {
                DefenseForcePhaseDatas[PhaseIdx].NumRemainingMrPinkyTargetActors++;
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
