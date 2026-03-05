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
        InitializeWaveData();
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

    void GGameLevel::HandleWave(float deltaTime)
    {
        if (!bIsDefenseForceLevel)
        {
            return;
        }

        if (bIsDefenseForceLevelFinished)
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Waves finished, FinalWave_%d", WaveIdx);

            return;
        }

        WaveStepTime += deltaTime;

        switch (DefenseForceWaveStepType)
        {
        case EDefenseForceWaveStepType::Preceeding:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Wave_%d, WaveStepType_Preceeding, Time_%.2f", WaveIdx, WaveStepTime);

            if (WaveStepTime < DefenseForceWaveDatas[WaveIdx].PreceedingTime)
            {
                break;
            }

            DefenseForceWaveStepType = EDefenseForceWaveStepType::Active;
            WaveStepTime = 0.0f;

            BuildWave();

            break;
        }
        case EDefenseForceWaveStepType::Active:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Wave_%d, WaveStepType_Active, Time_%.2f", WaveIdx, WaveStepTime);

            if (WaveStepTime < DefenseForceWaveDatas[WaveIdx].AllottedTime)
            {
                break;
            }

            DefenseForceWaveStepType = EDefenseForceWaveStepType::Proceeding;
            WaveStepTime = 0.0f;
            
            break;
        }
        case EDefenseForceWaveStepType::Proceeding:
        {
            debug::Output(debug::EOutputType::ToScreenFrameLife_C, "Wave_%d, WaveStepType_Proceeding, Time_%.2f", WaveIdx, WaveStepTime);

            if (WaveStepTime < DefenseForceWaveDatas[WaveIdx].ProceedingTime)
            {
                break;
            }

            if (DefenseForceWaveDatas.size() > (WaveIdx + 1))
            {
                WaveIdx++;
                DefenseForceWaveStepType = EDefenseForceWaveStepType::Preceeding;
                WaveStepTime = 0.0f;
            }
            else
            {
                DefenseForceWaveStepType = EDefenseForceWaveStepType::Null;
                bIsDefenseForceLevelFinished = true;
            }

            break;
        }
        case EDefenseForceWaveStepType::Null:
        {
            if (DefenseForceWaveDatas.size() > WaveIdx)
            {
                DefenseForceWaveStepType = EDefenseForceWaveStepType::Preceeding;
                WaveStepTime = 0.0f;
            }
            else
            {
                bIsDefenseForceLevelFinished = true;
            }

            break;
        }
        }
    }

    void GGameLevel::InitializeWaveData()
    {
        
    }

    void GGameLevel::BuildWave()
    {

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
