#include "PhysicsManager.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

#include "GameEngine/Actor/Actor.h"
#include "GameEngine/Actor/Planet/Planet.h"
#include "GameEngine/Actor/Player/Player.h"
#include "GameEngine/Actor/PressureWave/PressureWave.h"
#include "GameEngine/Actor/Projectile/Projectile.h"
#include "GameEngine/Actor/Prop/Prop.h"
#include "GameEngine/Actor/Trigger/Trigger.h"

namespace ge
{
    void GPhysicsManagerComp::Begin()
    {
        GManagerComp::Begin();
    }
    void GPhysicsManagerComp::Destroy()
    {
        GManagerComp::Destroy();
    }
    void GPhysicsManagerComp::AddPlayerInputComp(GPlayerInputComp* PlayerInputComp)
    {
        PlayerInputComps.push_back(PlayerInputComp);
    }
    void GPhysicsManagerComp::AddPhysicalComp(GPhysicalComp* PhysicalComp)
    {
        PhysicalComps.push_back(PhysicalComp);

        AActor* Actor = (AActor*)(PhysicalComp->GetActorRoot());
        Actor->SetPhysicalCompInPhysicsManager(true);
    }

    void GPhysicsManagerComp::AddPlanetNavigationComp(GPlanetNavigationComp* PlanetNavigationComp)
    {
        PlanetNavigationComps.push_back(PlanetNavigationComp);
    }

    void GPhysicsManagerComp::AddGravityWellComp(GGravityWellComp* GravityWellComp)
    {
        GravityWellComps.push_back(GravityWellComp);
    }

    void GPhysicsManagerComp::RemovePlayerInputComp(GPlayerInputComp* PlayerInputComp)
    {
        // Iterator for the vector
        auto it = PlayerInputComps.begin();

        // Iterate through the vector
        while (it != PlayerInputComps.end())
        {
            if (*it == PlayerInputComp)
            {
                PlayerInputComps.erase(it);

                return;
            }
            it++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PlayerInputComp_%s was not in PlayerInputComps", PlayerInputComp->GetCharName());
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

    void GPhysicsManagerComp::HandleForces(float deltaTime)
    {
        for (GPlayerInputComp* PlayerInputComp : PlayerInputComps)
        {
            math::MVector3 PlayerInputPosition = PlayerInputComp->GetGlobalTransformData().Position;
            math::MVector3 GravityAtPosition = GetGravityAtPosition(PlayerInputPosition);

            if (!math::MVector3::IsZeroVector(GravityAtPosition))
            {
                math::MVector3 LocalUp = math::MVector3::GetInverse(GravityAtPosition).GetNormalized();
                PlayerInputComp->SetLocalUp(LocalUp);
            }

            PlayerInputComp->ApplyInputAcceleration();

            if (PlayerInputComp->GetIsJumpQueued())
            {
                GPlanetNavigationComp* PlanetNavigationComp = ((APlayer*)(PlayerInputComp->GetActorRoot()))->PlanetNavigationComp;
                PlanetNavigationComp->Disembark(PlanetNavigationComp->GetEmbarkedPlanetPhysicalComp(), PlayerInputComp->GetJumpImpulseAcceleration());
            }
        }

        for (GPhysicalComp* PhysicalComp : PhysicalComps)
        {
            switch (PhysicalComp->GetPhysicalType())
            {
            case EPhysicalType::Planet:
            {
                break;
            }
            case EPhysicalType::Player:
            {
                PhysicalComp->AddAcceleration(GetGravityAtPosition(PhysicalComp->GetGlobalTransformData().Position));

                break;
            }
            case EPhysicalType::Projectile:
            {
                PhysicalComp->AddAcceleration(GetGravityAtPosition(PhysicalComp->GetGlobalTransformData().Position));

                break;
            }
            case EPhysicalType::Prop:
            {
                PhysicalComp->AddAcceleration(GetGravityAtPosition(PhysicalComp->GetGlobalTransformData().Position));

                break;
            }
            case EPhysicalType::Trigger:
            {
                break;
            }
            }
        }
    }

    void GPhysicsManagerComp::HandleDisplacement(float deltaTime)
    {
        for (GPhysicalComp* PhysicalComp : PhysicalComps)
        {
            if (PhysicalComp->GetPhysicsType() != EPhysicsType::Space)
            {
                continue;
            }

            math::MVector3 Displacement = PhysicalComp->GetLinearDisplacement(deltaTime);
            AActor* Actor = (AActor*)PhysicalComp->GetActorRoot();
            if (Actor == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: PhysicalComp_%s does not have a root actor", PhysicalComp->GetCharName());
                continue;
            }

            math::MTransformData LocalTransformData = Actor->GetLocalTransformData();
            LocalTransformData.Translate(Displacement);
            Actor->SetLocalTransformData(LocalTransformData);
        }

        for (GPlanetNavigationComp* PlanetNavigationComp : PlanetNavigationComps)
        {
            if (!PlanetNavigationComp->GetIsEmbarked())
            {
                continue;
            }

            AActor* Actor = (AActor*)PlanetNavigationComp->GetActorRoot();
            if (Actor == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: PlanetNavigationComp_%s does not have a root actor", PlanetNavigationComp->GetCharName());
                continue;
            }

            math::MTransformData LocalTransformData = PlanetNavigationComp->GetLocalTransformData();
            Actor->SetLocalTransformData(LocalTransformData);
        }
    }

    void GPhysicsManagerComp::HandlePlayerOrientation()
    {
        //for (GPlayerInputComp* PlayerInputComp : PlayerInputComps)
        //{
        //    APlayer* Player = (APlayer*)(PlayerInputComp->GetActorRoot());
        //    if (Player == nullptr)
        //    {
        //        debug::Output(debug::EOutputType::Always, "Error: PlayerInputComp has root actor null");
        //        continue;
        //    }

        //    if (Player->PlanetNavigationComp->GetIsEmbarked())
        //    {
        //        continue;
        //    }

        //    math::MTransformData TransformData = Player->GetLocalTransformData();
        //    TransformData.Rotation = math::MQuaternion::RotationFromVectorToVector(math::MVector3::UpVector(), PlayerInputComp->GetLocalUp());
        //}
    }



    void GPhysicsManagerComp::CheckCollisions()
    {
        ResetTriggerCollisions();
        // Iterate through all physical components
        for (GPhysicalComp* PhysicalComp1 : PhysicalComps)
        {
            for (GPhysicalComp* PhysicalComp2 : PhysicalComps)
            {
                if (PhysicalComp1->GetCollisionMask() == PhysicalComp2->GetCollisionMask()) continue;

                if (PhysicalComp1 == PhysicalComp2) continue;

                if (!GPhysicalComp::CalcCollision(PhysicalComp1, PhysicalComp2)) continue;

                HandleCollision(PhysicalComp1, PhysicalComp2);
            }
        }

        //for (GPhysicalComp* PhysicalComp : PhysicalComps)
        //{
        //    PhysicalComp->HandleOngoingCollisions();
        //}

    }

    void GPhysicsManagerComp::ResetTriggerCollisions()
    {
        for (GPhysicalComp* PhysicalComp : PhysicalComps)
        {
            ATrigger* Trigger = (ATrigger*)(PhysicalComp->GetActorRoot());
            if (Trigger != nullptr)
            {
                Trigger->ResetCollision();
            }
        }
    }

    math::MVector3 GPhysicsManagerComp::GetGravityAtPosition(math::MVector3 Position)
    {
        math::MVector3 Gravity = math::MVector3::ZeroVector();

        for (GGravityWellComp* GravityWellComp : GravityWellComps)
        {
            Gravity = Gravity + GravityWellComp->GetGravityAtPosition(Position);
        }
        return Gravity;
    }

    void GPhysicsManagerComp::HandleCollision(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2)
    {
        math::MVector3 Impulse = GPhysicalComp::CalcImpulse(PhysicalComp2, PhysicalComp1);

        switch (PhysicalComp1->GetPhysicalType())
        {
        case EPhysicalType::Planet: HandlePlanetCollisionImpact((GPlanetPhysicalComp*)PhysicalComp1); break;
        case EPhysicalType::Player: HandlePlayerCollisionImpact((GPlayerPhysicalComp*)PhysicalComp1, PhysicalComp2, Impulse); break;
        case EPhysicalType::PressureWave: HandlePressureWaveCollisionImpact((GPressureWavePhysicalComp*)PhysicalComp1); break;
        case EPhysicalType::Projectile: HandleProjectileCollisionImpact((GProjectilePhysicalComp*)PhysicalComp1, PhysicalComp2, Impulse); break;
        case EPhysicalType::Prop: HandlePropCollisionImpact((GPropPhysicalComp*)PhysicalComp1, PhysicalComp2, Impulse); break;
        case EPhysicalType::Trigger: HandleTriggerCollision((GTriggerPhysicalComp*)PhysicalComp1, PhysicalComp2); break;
        }

        switch (PhysicalComp2->GetPhysicalType())
        {
        case EPhysicalType::Planet: HandlePlanetCollisionImpact((GPlanetPhysicalComp*)PhysicalComp2); break;
        case EPhysicalType::Player: HandlePlayerCollisionImpact((GPlayerPhysicalComp*)PhysicalComp2, PhysicalComp1, math::MVector3::GetInverse(Impulse)); break;
        case EPhysicalType::PressureWave: HandlePressureWaveCollisionImpact((GPressureWavePhysicalComp*)PhysicalComp1); break;
        case EPhysicalType::Projectile: HandleProjectileCollisionImpact((GProjectilePhysicalComp*)PhysicalComp2, PhysicalComp1, math::MVector3::GetInverse(Impulse)); break;
        case EPhysicalType::Prop: HandlePropCollisionImpact((GPropPhysicalComp*)PhysicalComp2, PhysicalComp1, math::MVector3::GetInverse(Impulse)); break;
        case EPhysicalType::Trigger: HandleTriggerCollision((GTriggerPhysicalComp*)PhysicalComp2, PhysicalComp1); break;
        }

        HandleGameEntityCollision(PhysicalComp1, PhysicalComp2);
    }

    void GPhysicsManagerComp::HandlePlanetCollisionImpact(GPlanetPhysicalComp* TargetPhysicalComp)
    {
        APlanet* Planet = (APlanet*)TargetPhysicalComp->GetActorRoot();
        if (Planet == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root APlanet", TargetPhysicalComp->GetCharName());
            return;
        }

        // Planets shouldn't need much impact handling because they're big and should be static or in static orbits. Levels should be designed to avoid planet collision

        // ... but maybe one day this is where breakable planets would go
    }

    void GPhysicsManagerComp::HandlePlayerCollisionImpact(GPlayerPhysicalComp* TargetPhysicalComp, GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
    {
        if (std::isnan(Impulse.X))
        {
            debug::Output(debug::EOutputType::Physics, "%20s A1 Impulse: (%.2f, %.2f, %.2f)", this->GetCharName(), Impulse.X, Impulse.Y, Impulse.Z);

        }

        APlayer* Player = (APlayer*)TargetPhysicalComp->GetActorRoot();
        if (Player == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root APlayer", TargetPhysicalComp->GetCharName());
            return;
        }

        switch (InstigatingPhysicalComp->GetPhysicalType())
        {
        case EPhysicalType::Planet:
        {
            APlanet* Planet = (APlanet*)InstigatingPhysicalComp->GetActorRoot();
            if (Planet == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: InstigatingPhysicalComp_%s does not have a root APlanet", InstigatingPhysicalComp->GetCharName());
                return;
            }

            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space:
            {
                if (TargetPhysicalComp->CheckOngoingCollision(Planet->GetPhysicalComp()))
                {
                    return;
                }

                Player->PlanetNavigationComp->EmbarkOn(InstigatingPhysicalComp, TargetPhysicalComp->GetVelocity());

                break;
            }
            }

            break;
        }
        case EPhysicalType::Player:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Player->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::PressureWave:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Player->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Projectile:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Player->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Prop:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Player->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        }
    }

    void GPhysicsManagerComp::HandlePressureWaveCollisionImpact(GPressureWavePhysicalComp* TargetPhysicalComp)
    {
        APressureWave* PressureWave = (APressureWave*)TargetPhysicalComp->GetActorRoot();
        if (PressureWave == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root APressureWave", TargetPhysicalComp->GetCharName());
            return;
        }

        // Planets shouldn't need much impact handling because they're big and should be static or is static orbits. Levels should be designed to avoid planet collision

        // ... but maybe one day this is where breakable planets would go
    }

    void GPhysicsManagerComp::HandleProjectileCollisionImpact(GProjectilePhysicalComp* TargetPhysicalComp, GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
    {
        AProjectile* Projectile = (AProjectile*)TargetPhysicalComp->GetActorRoot();
        if (Projectile == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root AProjectile", TargetPhysicalComp->GetCharName());
            return;
        }

        switch (InstigatingPhysicalComp->GetPhysicalType())
        {
        case EPhysicalType::Planet:
        {
            APlanet* Planet = (APlanet*)InstigatingPhysicalComp->GetActorRoot();
            if (Planet == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: InstigatingPhysicalComp_%s does not have a root APlanet", InstigatingPhysicalComp->GetCharName());
                return;
            }

            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: Projectile->PlanetNavigationComp->EmbarkOn(InstigatingPhysicalComp, TargetPhysicalComp->GetVelocity()); break;
            }

            break;
        }
        case EPhysicalType::Player:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Projectile->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::PressureWave:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Projectile->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Projectile:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Projectile->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Prop:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Projectile->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        }
    }

    void GPhysicsManagerComp::HandlePropCollisionImpact(GPropPhysicalComp* TargetPhysicalComp, GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
    {
        AProp* Prop = (AProp*)TargetPhysicalComp->GetActorRoot();
        if (Prop == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root AProp ", TargetPhysicalComp->GetCharName());
            return;
        }

        switch (InstigatingPhysicalComp->GetPhysicalType())
        {
        case EPhysicalType::Planet:
        {
            APlanet* Planet = (APlanet*)InstigatingPhysicalComp->GetActorRoot();
            if (Planet == nullptr)
            {
                debug::Output(debug::EOutputType::Always, "Error: InstigatingPhysicalComp_%s does not have a root APlanet", InstigatingPhysicalComp->GetCharName());
                return;
            }

            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: Prop->PlanetNavigationComp->EmbarkOn(InstigatingPhysicalComp, TargetPhysicalComp->GetVelocity()); break;
            }

            break;
        }
        case EPhysicalType::Player:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Prop->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::PressureWave:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Prop->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Projectile:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Prop->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        case EPhysicalType::Prop:
        {
            switch (TargetPhysicalComp->GetPhysicsType())
            {
            case EPhysicsType::Space: TargetPhysicalComp->AddLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            case EPhysicsType::PlanetSurface: Prop->PlanetNavigationComp->AddEmbarkedLinearImpulse(InstigatingPhysicalComp, Impulse); break;
            }

            break;
        }
        }
    }
    void GPhysicsManagerComp::HandleTriggerCollision(GTriggerPhysicalComp* TargetPhysicalComp, GPhysicalComp* InstigatingPhysicalComp)
    {
        ATrigger* Trigger = (ATrigger*)TargetPhysicalComp->GetActorRoot();
        if (Trigger == nullptr)
        {
            debug::Output(debug::EOutputType::Always, "Error: TargetPhysicalComp_%s does not have a root ATrigger", TargetPhysicalComp->GetCharName());
            return;
        }

        Trigger->CheckMarkedPhysicalComps(InstigatingPhysicalComp);
    }
    void GPhysicsManagerComp::HandleGameEntityCollision(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2)
    {
        if ((PhysicalComp1->GetCollisionMask() == ECollisionMask::Bluey && PhysicalComp2->GetCollisionMask() == ECollisionMask::Pinky)||
            (PhysicalComp1->GetCollisionMask() == ECollisionMask::BlueyPlanet && PhysicalComp2->GetCollisionMask() == ECollisionMask::Pinky))
        {
            float Health1 = PhysicalComp1->GetHealth();
            float Health2 = PhysicalComp2->GetHealth();
            if (Health1 <= 0.0f ||
                Health2 <= 0.0f)
            {
                return;
            }

            if (PhysicalComp2->GetPhysicalType() == EPhysicalType::Trigger)
            {
                float debug = 1.0f;
            }

            float Damage1 = PhysicalComp1->GetDamage();
            float Damage2 = PhysicalComp2->GetDamage();

            Health1 -= Damage2;
            Health2 -= Damage1;

            PhysicalComp1->SetHealth(Health1);
            PhysicalComp2->SetHealth(Health2);

            debug::Output(debug::EOutputType::ToScreen, "HandleGameEntityCollision: Health1_%.01f, Health2_%.01f", Health1, Health2);

            //debug::Output(debug::EOutputType::ToScreen, "D1_%.02f NH1_%.02f, D2_%.02f NH2_%.02f.  PC1_%s Collided With PC2_%s", Damage1, Damage2, PhysicalComp1->GetHealth(), PhysicalComp2->GetHealth(), PhysicalComp1->GetActorRoot()->GetCharName(), PhysicalComp2->GetActorRoot()->GetCharName());

            if (Health1 <= 0.0f)
            {
                debug::Output(debug::ToScreenFrameLife_C, "Actor_%s, is CollisionMask_Bluey, and is now negative health_%.0f", PhysicalComp1->GetActorRoot()->GetName(), Health1);
            }

            if (Health2 <= 0.0f)
            {
                ((AMrBluey*)GAMEWORLD->GameManagerComp->GetPlayer())->ReceiveMoney(PhysicalComp2->GetReward());                 
                ((AActor*)(PhysicalComp2->GetActorRoot()))->Destroy();
            }

            if (PhysicalComp1->GetCollisionMask() == ECollisionMask::BlueyPlanet)
            {
                ADefenseForcePlanet* DefenseForcePlanet = ((ADefenseForcePlanet*)PhysicalComp1->GetActorRoot());
                DefenseForcePlanet->SetHealth(Health1);
            }

            //GGameEntityComp* GameEntityComp1 = PhysicalComp1->GetGameEntityComp();
            //GGameEntityComp* GameEntityComp2 = PhysicalComp2->GetGameEntityComp();

            //if (!GameEntityComp1->GetIsGameEntityDataSet() ||
            //    !GameEntityComp2->GetIsGameEntityDataSet())
            //{
            //    return;
            //}

            //if (GameEntityComp1->GetShouldBeDead() ||
            //    GameEntityComp2->GetShouldBeDead())
            //{
            //    return;
            //}
            //debug::Output(debug::EOutputType::ToScreen, "GameEntityComp1_%s and GameEntityComp2_%s", GameEntityComp1->GetActorRoot()->GetCharName(), GameEntityComp2->GetActorRoot()->GetCharName());
            //GameEntityComp1->TakeDamage(GameEntityComp2->GetDamage());
            //GameEntityComp2->TakeDamage(GameEntityComp1->GetDamage());
        }
    }
};
