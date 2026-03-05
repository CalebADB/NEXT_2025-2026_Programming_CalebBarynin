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

        BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 1.0f, 20.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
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

    void GDefenseForceLevel1::InitializeWaveData()
    {
        GGameLevel::InitializeWaveData();

        FDefenseForceWaveData DefenseForceWaveData1;

        DefenseForceWaveData1.PreceedingTime = 5.0f;
        DefenseForceWaveData1.bIsTimed = true;
        DefenseForceWaveData1.AllottedTime = 10.0f;
        DefenseForceWaveData1.ProceedingTime = 5.0f;

        DefenseForceWaveDatas.push_back(DefenseForceWaveData1);


        FDefenseForceWaveData DefenseForceWaveData2;

        DefenseForceWaveData2.PreceedingTime = 5.0f;
        DefenseForceWaveData2.bIsTimed = true;
        DefenseForceWaveData2.AllottedTime = 10.0f;
        DefenseForceWaveData2.ProceedingTime = 5.0f;

        DefenseForceWaveDatas.push_back(DefenseForceWaveData2);
    }

    void GDefenseForceLevel1::BuildWave()
    {
        GGameLevel::BuildWave();

        switch (WaveIdx)
        {
        case 0:
        {
            // Pink
            BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster,
                math::MVector3::UpVector() * 20,
                10.0f, -45.0f);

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

            APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
            PlanetStore->Initialize(Player->GetName(), BrownDefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);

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
        }
    }
}
