#include "GameLevel.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Comp/UI/Overlay/UIDefenseForceNavOverlayComp.h"
#include "GameEngine/Comp/UI/Overlay/UIDefenseForceMenuOverlayComp.h"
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
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForceLevel1, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForceLevel2, nullptr));
        LevelSelectButtonCompMap.emplace(std::pair<EGameLevelType, GUILevelSelectButtonComp*>(EGameLevelType::DefenseForceLevel3, nullptr));
    }

    void GGameLevel::Initialize(GGameData* GameData)
    {
        InitializePhaseData();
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
        Player->Initialize("Default Player", 1.0f, math::MVector3(0.0f, 0.0, 0), 1, math::MVector3(0, 0, 0));
    }

    AMrBluey* GGameLevel::BuildMrBluey(GGameData* GameData, math::MVector3 Position)
    {
        AMrBluey* MrBluey = GAMEWORLD->SpawnActor<AMrBluey>(std::string("MrBluey"), GAMEWORLD, Position, math::MQuaternion::Identity());
        MrBluey->Initialize(
            GameData,
            DefenseForceRuleData,
            1.0f, math::MVector3(0, 0.0f, 0), math::MVector3::GetColorDarkGold()
        );
        MrBluey->SetGameEntityData(GameData->MrBlueyEntityData);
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
        if (!bIsDefenseForceLevel)
        {
            return false;
        }

        AMrBluey* MrBluey = (AMrBluey*)Player;

        if (MrBluey == nullptr)
        {
            return false;
        }

        if (bIsDefenseForceLevelFinished)
        {
            return false;
        }

        if (MrBluey->GetIsGameWon())
        {
            bIsDefenseForceLevelFinished = true;
        }

        return MrBluey->GetIsGameWon();
    }

    void GGameLevel::HandlePhase(float deltaTime)
    {
        if (!bIsDefenseForceLevel)
        {
            return;
        }

        if (bIsDefenseForceLevelFinished)
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Phases finished, FinalPhase_%d", PhaseIdx);

            return;
        }

        PhaseStepTime += deltaTime;

        switch (DefenseForcePhaseStepType)
        {
        case EDefenseForcePhaseStepType::Preceeding:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Phase_%d, PhaseStepType_Preceeding, Time_%.2f", PhaseIdx, PhaseStepTime);

            if (PhaseStepTime < DefenseForcePhaseDatas[PhaseIdx].PreceedingTime)
            {
                break;
            }

            DefenseForcePhaseStepType = EDefenseForcePhaseStepType::Active;
            PhaseStepTime = 0.0f;

            BuildPhase();

            break;
        }
        case EDefenseForcePhaseStepType::Active:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Phase_%d, PhaseStepType_Active", PhaseIdx, PhaseStepTime);

            bool bIsPhaseEnded = false;

            for (EDefenseForcePhaseEndType PhaseEndType : DefenseForcePhaseDatas[PhaseIdx].PhaseEndTypes)
            {
                switch (PhaseEndType)
                {
                case EDefenseForcePhaseEndType::Timed:
                { 
                    if (PhaseStepTime > DefenseForcePhaseDatas[PhaseIdx].AllottedTime)
                    {
                        bIsPhaseEnded = true;
                    }

                    break;
                }
                case EDefenseForcePhaseEndType::MrPinkyTargetsDestroyed:
                {
                    bIsPhaseEnded = GetIsMrPinkyTargetsDestroyed();


                    break;
                }
                case EDefenseForcePhaseEndType::TutorialStepsCompleted:
                {
                    DefenseForcePhaseDatas[PhaseIdx].NumMrBlueyTutorialActors = 0;
                    for (AActor* MrBlueyTutorialActor : DefenseForcePhaseDatas[PhaseIdx].MrBlueyTutorialActors)
                    {
                        if (MrBlueyTutorialActor == nullptr)
                        {
                            debug::Output(debug::EOutputType::Always, "Error: MrBlueyTutorialActor is nullptr");
                            continue;
                        }

                        if (MrBlueyTutorialActor->GetIsAlive())
                        {
                            DefenseForcePhaseDatas[PhaseIdx].NumMrBlueyTutorialActors++;
                        }

                    }

                    if (0 <= DefenseForcePhaseDatas[PhaseIdx].NumMrBlueyTutorialActors)
                    {
                        bIsPhaseEnded = true;
                    }

                    break;
                }
                }
            }

            if (!bIsPhaseEnded)
            {
                break;
            }

            DefenseForcePhaseStepType = EDefenseForcePhaseStepType::Proceeding;
            PhaseStepTime = 0.0f;
            
            break;
        }
        case EDefenseForcePhaseStepType::Proceeding:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Phasee_%d, PhaseStepType_Proceeding, Time_%.2f", PhaseIdx, PhaseStepTime);

            if (PhaseStepTime < DefenseForcePhaseDatas[PhaseIdx].ProceedingTime)
            {
                break;
            }

            if (DefenseForcePhaseDatas.size() > (PhaseIdx + 1))
            {
                PhaseIdx++;
                DefenseForcePhaseStepType = EDefenseForcePhaseStepType::Preceeding;
                PhaseStepTime = 0.0f;
            }
            else
            {
                DefenseForcePhaseStepType = EDefenseForcePhaseStepType::Null;
                bIsDefenseForceLevelFinished = true;
            }

            break;
        }
        case EDefenseForcePhaseStepType::Null:
        {
            if (DefenseForcePhaseDatas.size() > PhaseIdx)
            {
                DefenseForcePhaseStepType = EDefenseForcePhaseStepType::Preceeding;
                PhaseStepTime = 0.0f;
            }
            else
            {
                bIsDefenseForceLevelFinished = true;
            }

            break;
        }
        }
    }

    FDefenseForcePhaseData GGameLevel::GetDefenseForcePhaseData()
    {
        return DefenseForcePhaseDatas[PhaseIdx];
    }

    EDefenseForcePhaseStepType GGameLevel::GetDefenseForcePhaseStepType()
    {
        return DefenseForcePhaseStepType;
    }

    float GGameLevel::GetPhaseStepTime()
    {
        return PhaseStepTime;
    }

    void GGameLevel::InitializePhaseData()
    {
        
    }

    void GGameLevel::BuildPhase()
    {

    }

    bool GGameLevel::GetIsMrPinkyTargetsDestroyed()
    {
        return false;
    }

    void GTitleMenuGameLevel::Initialize(GGameData* GameData)
    {
        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());

        GUITitleMenuOverlayComp* UITitleMenuOverlayComp = GAMEWORLD->NewComp<GUITitleMenuOverlayComp>("UITitleMenuOverlayComp");

        UITitleMenuOverlayComp->Initialize(
            MrBluey,
            LevelSelectButtonCompMap[EGameLevelType::StoreMenu],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel1],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel2],
            LevelSelectButtonCompMap[EGameLevelType::DefenseForceLevel3],
            GameData->DefenseForceLevel1Reward,
            GameData->DefenseForceLevel2Reward,
            GameData->DefenseForceLevel3Reward,
            GameData->MrBluey.DefenseForceLevelsUnlocked
            );
        UIInteractiveOverlayComp = UITitleMenuOverlayComp;
    }

    void GStoreMenuGameLevel::Initialize(GGameData* GameData)
    {
        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());

        GUIStoreMenuOverlayComp* UIStoreMenuOverlayComp = GAMEWORLD->NewComp<GUIStoreMenuOverlayComp>("StoreMenuOverlayComp");
        UIStoreMenuOverlayComp->Initialize(MrBluey, LevelSelectButtonCompMap[EGameLevelType::TitleMenu], GameData);
        UIInteractiveOverlayComp = UIStoreMenuOverlayComp;
    }
}
