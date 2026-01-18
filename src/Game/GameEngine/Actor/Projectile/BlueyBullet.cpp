#include "BlueyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void ABlueyBullet::Begin()
    {
        ABullet::Begin();

    }

    void ABlueyBullet::Initialize(math::MVector3 Velocity)
    {
        ABullet::Initialize(0.3f, Velocity);
    }

    void ABlueyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);

    }
    void ABlueyBullet::Render()
    {
        ABullet::Render();
    }
};
