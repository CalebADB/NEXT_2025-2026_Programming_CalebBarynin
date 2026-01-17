#include "PinkyBlasterTurret.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include <random>

namespace ge
{
    void APinkyBlasterTurret::Begin()
    {
        ATurret::Begin();

        SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("GolfHoleShapeComp"));
        AttachComp(PhysicalComp, SphereShapeComp);
        PhysicalComp->AddShape(SphereShapeComp);
    }

    void APinkyBlasterTurret::Initialize(AGolfBall* GolfBall, ASpherePlanet* SpherePlanet, math::MVector3 Velocity)
    {
        ATurret::Initialize(Velocity);
        ATurret::AddMarkedActorNames(GolfBall->GetName());
       
        SpherePlanet->AttachActor(this);
        BuildPlanetOffset(SpherePlanet->GetRadius());

        SphereShapeComp->Initialize(1.0f, true, math::MVector3::GetColorGreen(), false);
    }

    void APinkyBlasterTurret::Update(float deltaTime)
    {
        ATurret::Update(deltaTime);

        if (GetIsColliding())
        {
             bIsBallHoled = true;
        }
    }
    void APinkyBlasterTurret::Render()
    {
        ATurret::Render();
    }

    void APinkyBlasterTurret::BuildPlanetOffset(float PlanetRadius)
    {
        static std::mt19937 RnG{ std::random_device{}() };

        float RandRoll = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / math::M_DEG360));
        float RandPitch = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / math::M_DEG360));
        float RandYaw = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / math::M_DEG360));

        math::MQuaternion RadialCoord = math::MQuaternion::FromEuler(math::MVector3(RandRoll, RandPitch, RandYaw));
        math::MVector3 LocalPosition = math::MVector3::UpVector().GetRotatedBy(RadialCoord) * (PlanetRadius);
        SetLocalTransformData(math::MTransformData(LocalPosition, RadialCoord, math::MVector3::OneVector()));
    }
};
