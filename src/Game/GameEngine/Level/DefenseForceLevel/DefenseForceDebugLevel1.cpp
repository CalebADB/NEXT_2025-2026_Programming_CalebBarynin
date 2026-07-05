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

        DebugPlanet = GAMEWORLD->SpawnActor<ASpherePlanet>(std::string("DebugPlanet"), GAMEWORLD, math::MVector3(10.0f, 10.0f, 10.0f), math::MQuaternion::Identity());
        DebugPlanet->Initialize(1.0f, math::MVector3::ZeroVector(), 4.0f, 0.0f, 0.0f, math::MVector3::GetColorWhite());

        AMrBluey* MrBluey = BuildMrBluey(GameData, math::MVector3::ZeroVector());
	}

    void GDefenseForceDebugLevel1::InitializePhaseData()
    {
        GGameLevel::InitializePhaseData();
    }

    void GDefenseForceDebugLevel1::BuildPhase()
    {
        GGameLevel::BuildPhase();
    }

}
