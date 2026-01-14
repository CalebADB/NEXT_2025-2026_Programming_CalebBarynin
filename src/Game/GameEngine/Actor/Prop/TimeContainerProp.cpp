#include "TimeContainerProp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void ATimeContainerProp::Begin()
    {
        AProp::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("TimeContainerPropShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }
    void ATimeContainerProp::Initialize(float Mass, math::MVector3 Velocity, float Radius, math::MVector3 Color)
    {
        AProp::Initialize(Mass, Velocity, Radius);

        SphereShapeComp->Initialize(Radius, true, Color, false);
    }

    void ATimeContainerProp::Update(float deltaTime)
    {
        AProp::Update(deltaTime);
    }
    void ATimeContainerProp::Render()
    {
        AProp::Render();
    }

};
