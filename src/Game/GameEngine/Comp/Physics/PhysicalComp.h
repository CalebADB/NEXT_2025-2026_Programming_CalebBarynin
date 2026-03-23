#ifndef _GPHYSICALCOMP_H
#define _GPHYSICALCOMP_H

#include <list>
#include <map>
#include <vector>

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"
#include "GameEngine/Comp/Manager/Game/GameData.h"

namespace ge 
{
    enum struct EPhysicalType
    {
        Null,
        Planet,
        Player,
        PressureWave,
        Projectile,
        Prop,
        Trigger
    };
    enum struct EPhysicsType
    {
        Space,
        PlanetSurface
    };

    // Main physics component class
    class GPhysicalComp : public GComp
    {
    public:
        const float MAX_SPEED = 15.0f;

    protected:
        float MaxCollisionBound = 0.0;
        std::list<GShapeComp*> Shapes;
        std::vector<GPhysicalComp*> OngoingCollidingPhysicalComps;
        std::map<GPhysicalComp*, int> OngoingCollidingPhysicalCompBufferFrames;

        EPhysicalType PhysicalType = EPhysicalType::Null;
        EPhysicsType PhysicsType = EPhysicsType::Space;
        ECollisionMask CollisionMask = ECollisionMask::Null;
        float Mass = 1.0f;
        float CoefficientOfFriction = 0.80f;
        math::MVector3 FrameAcceleration = math::MVector3::ZeroVector();
        std::list<math::MVector3> Impulses; //Velocity = Velocity + (Impulse / Mass);
        math::MVector3 Velocity = math::MVector3::ZeroVector();
        math::MVector3 PlanetSurfaceVelocity = math::MVector3::ZeroVector();

        // Game
        float BaseHealth = 2.0f;
        float Health = 2.0f;
        float Damage = 1.0f;
        int Reward = 1;

    public:
        GPhysicalComp(const std::string& Name) 
            : 
            GComp(Name)
        {};

        virtual void Begin();
        void Initialize(float Mass, math::MVector3 Velocity);

        virtual void Destroy();

    protected:
        virtual void Update(float deltaTime);

    public:
        static bool CalcCollision(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2);
        static math::MVector3 CalcImpulse(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2);

        EPhysicalType GetPhysicalType() const { return PhysicalType; }
        EPhysicsType GetPhysicsType() const { return PhysicsType; }
        ECollisionMask GetCollisionMask() const { return CollisionMask; }
        void SetPhysicsType(const EPhysicsType PhysicsType);
        void SetCollisionMask(const ECollisionMask CollisionMask);
        float GetMass() const { return Mass; }
        float GetCoefficientOfFriction() const { return CoefficientOfFriction; }
        math::MVector3 GetVelocity() const { return Velocity; }
        virtual float GetMaxSize() const { return MaxCollisionBound; }
        void SetPlanetSurfaceVelocity(math::MVector3 PlanetSurfaceVelocity);
        virtual void AddShape(GShapeComp* Shape);
        void AddAcceleration(math::MVector3 Acceleration);
        math::MVector3 GetLinearDisplacement(float deltaTime);
        void AddLinearImpulse(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse);
        void AddOngoingCollisionBufferFrames(GPhysicalComp* InstigatingPhysicalComp, int BufferFrames);
        bool CheckOngoingCollision(GPhysicalComp* InstigatingPhysicalComp);
        bool CheckOngoingCollisionBufferFrames(GPhysicalComp* InstigatingPhysicalComp);
        void HandleOngoingCollisions();
        void StopMovement();

        // Game
        void SetBaseHealth(float BaseHealth);
        void SetHealth(float Health);
        void SetDamage(float Damage);
        void SetReward(float Reward);
        float GetBaseHealth();
        float GetHealth();
        float GetDamage();
        int GetReward();
    };

    class GPlanetPhysicalComp : public GPhysicalComp
    {
    public:
        GPlanetPhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {};
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);
    };
    
    class GPlayerPhysicalComp : public GPhysicalComp
    {
    public:
        GPlayerPhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {};
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);

    };

    class GPressureWavePhysicalComp : public GPhysicalComp
    {
    public:
        GPressureWavePhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {};
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);
    };

    class GProjectilePhysicalComp : public GPhysicalComp
    {
    private:
        int DebugReturn = 1;
        int Debug2 = 2;
    public:
        GProjectilePhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {};
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);

    public:
        int DebugProjectilePhysicalComp();

    };

    class GPropPhysicalComp : public GPhysicalComp
    {
    public:
        GPropPhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {
        };
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);
    };

    class GTriggerPhysicalComp : public GPhysicalComp
    {
    public:
        GTriggerPhysicalComp(const std::string& Name)
            :
            GPhysicalComp(Name)
        {
        };
        virtual void Begin();

    protected:
        virtual void Update(float deltaTime);
    };
}


#endif // _GPHYSICALCOMP_H
