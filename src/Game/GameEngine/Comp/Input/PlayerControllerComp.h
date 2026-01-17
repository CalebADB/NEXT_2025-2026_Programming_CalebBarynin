#ifndef _GPLAYERCONTROLLER_H
#define _GPLAYERCONTROLLER_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Physics/PhysicalComp.h"
#include "GameEngine/Comp/Physics/PlanetNavigationComp.h"
#include "GameEngine/Actor/Effect/ParticleEffect.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"

namespace ge
{
    class GPlayerControllerComp : public GComp
    {
    protected:
        GCameraComp* CameraComp = nullptr;
        GPhysicalComp* PhysicalComp = nullptr;
        GPlanetNavigationComp* PlanetNavigationComp = nullptr;
        AParticleEffect* ParticleEffect = nullptr;

        EGameInputType GameInputType = EGameInputType::Cursor;

        float ControllerStickDeadZone = 0.4f;
        float ControllerTriggerDeadZone = 0.02f;

        float SurfaceForce = 0;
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
        void SetInputType(EGameInputType GameInputType);

        bool IsJumpQueued() const { return bIsJumpQueued; }
        void SetLocalUp(math::MVector3 LocalUp);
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
    };
}

#endif // _GPLAYERCONTROLLER_H
