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
        bIsDefenseForceLevel = true;

        ABrownDefenseForcePlanet* BrownDefenseForcePlanet = GAMEWORLD->SpawnActor<ABrownDefenseForcePlanet>(std::string("DefenseForcePlanet1"), GAMEWORLD, math::MVector3(0.0f, 1.0f, 20.0f), math::MQuaternion::Identity());
        BrownDefenseForcePlanet->Initialize();

        // Bluey
        //BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::BlueyBlaster, math::MVector3(5.0f, 2.0f, 0.0f));
        // Shotgun
        // Spray
        // Laser

        // Pink
        int PinkyBlasterTurretCount = 5;
        for (int Idx = 0; Idx < PinkyBlasterTurretCount; Idx++)
        {
            float Radius = 20.0f;
            if (Idx % 2) Radius = 25.0f;
            
            BrownDefenseForcePlanet->AttemptPlaceTurret(ETurretType::PinkyBlaster,
                math::MVector3::UpVector().GetRotatedBy(math::MQuaternion::FromAxisAngle(math::MVector3::ForwardVector(), Idx * (math::M_DEG360 / PinkyBlasterTurretCount))) * Radius,
                10.0f, -45.0f);
        }
        // Wall Turrets
        // Canon 


        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3(10.0f, 10.0f, 10.0f));
        MrBluey->PlayerBuildingArmComp->UnlockDefenseForcePlanet(BrownDefenseForcePlanet);

        APlanetStore* PlanetStore = GAMEWORLD->SpawnActor<APlanetStore>(std::string("PlanetStore"), GAMEWORLD, math::MVector3(0.0f, 0.0f, 0.0f), math::MQuaternion::Identity());
        PlanetStore->Initialize(MrBluey->GetName(), BrownDefenseForcePlanet, math::MVector3::BackwardVector(), 2.0f);
        MrBluey->AddPlanetStore(PlanetStore);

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


    void GDefenseForceDebugLevel1::BuildWave()
    {
        GGameLevel::BuildWave();

        switch (WaveIdx)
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
