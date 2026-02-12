#ifndef _GPLAYERINPUTCOMP_H
#define _GPLAYERINPUTCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Effect/ParticleEffect.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"

namespace ge
{
    class GPlayerInputComp : public GComp
    {
    protected:
        GCameraComp* CameraComp = nullptr;
        GPhysicalComp* PhysicalComp = nullptr;
        GPlanetNavigationComp* PlanetNavigationComp = nullptr;
        AParticleEffect* ParticleEffect = nullptr;

        EGameInputType GameInputType = EGameInputType::Cursor;

        float ControllerStickDeadZone = 0.1f;
        float ControllerTriggerDeadZone = 0.02f;

        float SurfaceForce = 0;
        float SpaceForce = 0;
        bool bIsSpaceForceApplied = true;

        math::MVector3 FrameAcceleration = math::MVector3::ZeroVector();
        math::MVector3 LocalUp = math::MVector3::UpVector();
        math::MVector3 LocalHorizontalFrameAcceleration = math::MVector3::ZeroVector();

        bool bIsJumpQueued = false;
        float JumpImpulseFactor = 0;

    public:
        GPlayerInputComp(const std::string& Name)
            :
            GComp(Name)
        {}

        void Initialize(GCameraComp* CameraComp, GPhysicalComp* PhysicalComp, GPlanetNavigationComp* PlanetNavigationComp, AParticleEffect* ParticleEffect);

        virtual void Destroy();

    protected:
        virtual void Update(float deltaTime);

    public:
        void SetInputType(EGameInputType GameInputType);

        bool GetIsJumpQueued() const { return bIsJumpQueued; }
        void SetLocalUp(math::MVector3 LocalUp);
        math::MVector3 GetLocalUp() const { return LocalUp; }
        void ApplyInputAcceleration();
        math::MVector3 GetJumpImpulseAcceleration();

    public:
        //Game Functions
        float GetFrameAcceleration();
        void SetIsSpaceForceApplied(bool bIsSpaceForceApplied);
        void SetSpaceForce(float SpaceForce);
        void SetJumpImpulseFactor(float JumpImpulseFactor);
        void SetSurfaceForce(float SurfaceForce);

    private:
        void UpdateFrameAcceleration();
        void GetFrameAccelerationFromCursor(math::MQuaternion ForwardRotation);
        void GetSpaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation);
        void GetPlanetSurfaceFrameAccelerationFromCursor(math::MQuaternion ForwardRotation);
        void GetFrameAccelerationFromController(math::MQuaternion ForwardRotation);
        void GetSpaceFrameAccelerationFromController(math::MQuaternion ForwardRotation);
        void GetPlanetSurfaceFrameAccelerationFromController(math::MQuaternion ForwardRotation);

        void UpdateLocalHorizontalInput();
        void GetLocalHorizontalInputFromCursor();
        void GetLocalHorizontalInputFromController();
    };
}

#endif // _GPLAYERINPUTCOMP_H
