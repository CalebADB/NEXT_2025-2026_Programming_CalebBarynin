#ifndef _GPLANETNAVIGATORCOMP_H
#define _GPLANETNAVIGATORCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Physics/PhysicalComp.h"

namespace ge
{
    // Main physics component class
    class GPlanetNavigationComp : public GComp
    {
    protected:
        GPhysicalComp* PhysicalComp = nullptr;
        float GroundDisplacement = 0.0;

        GPlanetPhysicalComp* EmbarkedPlanetPhysicalComp = nullptr;
        math::MVector3 PlanetNorthPole = math::MVector3::UpVector();
        math::MQuaternion SphericalLocation = math::MQuaternion::Identity();
        math::MQuaternion AngularDirection = math::MQuaternion::Identity();
        float PlanetRadius = 0.0f;
        float NavigatorTangentialSpeed = 0.0f;
        math::MVector3 NavigatorInputImpulse = math::MVector3::ZeroVector();

        // Turret Track Properties
        float MinDistanceToSnap = 2.0f;
        bool bIsSnappedToTurretTrack = false;
        math::MVector3 TurretTrackAxis = math::MVector3::ZeroVector();
        float TurretTrackCorrectionFactor = 5.0f;
        float TurretTrackFrictionFactor = 1.5f;
        math::MVector3 LocalHorizontalFrameAcceleration = math::MVector3::ZeroVector();


    public:
        GPlanetNavigationComp(const std::string& Name)
            :
            GComp(Name)
        {};

        void Initialize(GPhysicalComp* PhysicalComp, float GroundDisplacement);

        virtual void Destroy();

    protected:
        virtual void Update(float deltaTime);

    public:
        bool GetIsEmbarked() const { return PhysicalComp->GetPhysicsType() == EPhysicsType::PlanetSurface; }
        virtual void EmbarkOn(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 NavigatorVelocity);
        virtual void AddEmbarkedLinearImpulse(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse);
        virtual void Disembark(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse);

        bool GetIsSnappedToTurretTrack() const { return bIsSnappedToTurretTrack; }
        math::MVector3 GetTurretTrackAxis();
        bool AttemptSnapToTurretTrack();
        void ReleaseTurretTrack();

        void AddSurfaceImpulse(math::MVector3 SurfaceImpulse);
        void SetLocalHorizontalFrameAcceleration(math::MVector3 LocalHorizontalInput);
        void ApplyTangentialAcceleration(float deltaTime);

        void ApplyTurretTrackTangentialAcceleration(float deltaTime);

        math::MTransformData GetLocalTransformData();

        GPlanetPhysicalComp* GetEmbarkedPlanetPhysicalComp() const;
        math::MVector3 GetNavigatorUp();
    };
}

#endif // _GPLANETNAVIGATORCOMP_H
