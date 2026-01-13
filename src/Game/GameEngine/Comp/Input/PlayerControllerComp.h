#ifndef _GPLAYERCONTROLLER_H
#define _GPLAYERCONTROLLER_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Effect/ParticleEffect.h"

namespace ge
{
    class GPlayerControllerComp : public GComp
    {
    protected:
        GCameraComp* CameraComp = nullptr;
        GPhysicalComp* PhysicalComp = nullptr;
        GPlanetNavigationComp* PlanetNavigationComp = nullptr;
        AParticleEffect* ParticleEffect = nullptr;

        float SurfaceForce = 600;
        float SpaceForce = 0;
        bool bIsSpaceForceApplied = true;

        math::MVector3 FrameAcceleration = math::MVector3::ZeroVector();
        math::MVector3 LocalUp = math::MVector3::ZeroVector();

        bool bIsJumpQueued = false;
        float JumpImpulseFactor = 0;

    public:
        GPlayerControllerComp(const std::string& Name)
            :
            GComp(Name)
        {}

        void Initialize(GCameraComp* CameraComp, GPhysicalComp* PhysicalComp, GPlanetNavigationComp* PlanetNavigationComp, AParticleEffect* ParticleEffect);

        virtual void Destroy();

    protected:
        virtual void Update(float deltaTime);

    public:
        bool IsJumpQueued() const { return bIsJumpQueued; }
        void SetLocalUp(math::MVector3 LocalUp);
        void ApplyInputAcceleration();
        math::MVector3 GetJumpImpulse();

    public:
        //Game Functions
        float GetFrameAcceleration();
        void SetIsSpaceForceApplied(bool bIsSpaceForceApplied);
        void SetSpaceForce(float SpaceForce);
        void SetJumpImpulseFactor(float JumpImpulseFactor);

    private:
        void UpdateFrameAcceleration();
    };
}

#endif // _GPLAYERCONTROLLER_H
