#include "Projectile.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void AProjectile::Begin()
    {
        AActor::Begin();

        PhysicalComp = GAMEWORLD->NewComp<GProjectilePhysicalComp>(std::string("PropPhysicalComp"));
        AttachComp(this, PhysicalComp);

        PlanetNavigationComp = GAMEWORLD->NewComp<GPlanetNavigationComp >(std::string("PlanetNavigationComp"));
        AttachComp(this, PlanetNavigationComp);
    }

    void AProjectile::Initialize(float Mass, math::MVector3 Velocity, float GroundDisplacement)
    {
        PhysicalComp->Initialize(Mass, Velocity);
        PlanetNavigationComp->Initialize(PhysicalComp, GroundDisplacement);
    }

    void AProjectile::Update(float deltaTime)
    {


        AActor::Update(deltaTime);
    }
    void AProjectile::Render()
    {


        AActor::Render();
    }

};
