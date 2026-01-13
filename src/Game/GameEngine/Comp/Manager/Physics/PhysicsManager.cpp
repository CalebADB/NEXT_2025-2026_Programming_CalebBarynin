#include "PhysicsManager.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void GPhysicsManagerComp::Begin()
    {
        GManagerComp::Begin();

        Octree = GAMEWORLD->NewObject<GOctree>("Octree");
        Octree->Initialize(math::MVector3::ZeroVector(), 2000.0f);
    }
    void GPhysicsManagerComp::Destroy()
    {
        Octree->Destroy();

        GManagerComp::Destroy();
    }
    void GPhysicsManagerComp::AddPlayerControllerComp(GPlayerControllerComp* PlayerControllerComp)
    {
        PlayerControllerComps.push_back(PlayerControllerComp);
    }
    void GPhysicsManagerComp::AddPhysicalComp(GPhysicalComp* PhysicalComp)
    {
        PhysicalComps.push_back(PhysicalComp);
        Octree->Insert(PhysicalComp);
    }

    void GPhysicsManagerComp::AddPlanetNavigationComp(GPlanetNavigationComp* PlanetNavigationComp)
    {
        PlanetNavigationComps.push_back(PlanetNavigationComp);
    }

    void GPhysicsManagerComp::AddGravityWellComp(GGravityWellComp* GravityWellComp)
    {
        GravityWellComps.push_back(GravityWellComp);
    }

    void GPhysicsManagerComp::RemovePlayerControllerComp(GPlayerControllerComp* PlayerControllerComp)
    {
        // Iterator for the vector
        auto it = PlayerControllerComps.begin();

        // Iterate through the vector
        while (it != PlayerControllerComps.end())
        {
            if (*it == PlayerControllerComp)
            {
                PlayerControllerComps.erase(it);

                return;
            }
            it++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PlayerControllerComp_%s was not in PlayerControllerComps", PlayerControllerComp->GetCharName());
    }

    void GPhysicsManagerComp::RemovePhysicalComp(GPhysicalComp* PhysicalComp)
    {
        // Iterator for the vector
        auto it = PhysicalComps.begin();

        // Iterate through the vector
        while (it != PhysicalComps.end())
        {
            if (*it == PhysicalComp)
            {
                Octree->Remove(PhysicalComp);
                PhysicalComps.erase(it);
                return;
            }
            it++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PhysicalComp_%s was not in PhysicalComps", PhysicalComp->GetCharName());
    }

    void GPhysicsManagerComp::RemovePlanetNavigationComp(GPlanetNavigationComp* PlanetNavigationComp)
    {
        // Iterator for the vector
        auto it = PlanetNavigationComps.begin();

        // Iterate through the vector
        while (it != PlanetNavigationComps.end())
        {
            if (*it == PlanetNavigationComp)
            {
                PlanetNavigationComps.erase(it);

                return;
            }
            it++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PlanetNavigationComp_%s was not in PlanetNavigationComps", PlanetNavigationComp->GetCharName());
    }

    void GPhysicsManagerComp::RemoveGravityWellComp(GGravityWellComp* GravityWellComp)
    {
        // Iterator for the vector
        auto it = GravityWellComps.begin();

        // Iterate through the vector
        while (it != GravityWellComps.end())
        {
            if (*it == GravityWellComp)
            {
                GravityWellComps.erase(it);

                return;
            }
            it++;
        }
    }
};
