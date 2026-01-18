#include "PinkyBullet.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void APinkyBullet::Begin()
    {
        ABullet::Begin();

    }

    void APinkyBullet::Initialize(math::MVector3 Velocity)
    {
        //ABullet::Initialize(Velocity);
    }

    void APinkyBullet::Update(float deltaTime)
    {
        ABullet::Update(deltaTime);


    }
    void APinkyBullet::Render()
    {
        ABullet::Render();
    }
};
