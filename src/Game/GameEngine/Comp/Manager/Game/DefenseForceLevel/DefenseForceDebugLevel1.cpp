#include "DefenseForceDebugLevel1.h"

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
    void GDefenseForceDebugLevel1::Initialize(GGameData* GameData)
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
}
