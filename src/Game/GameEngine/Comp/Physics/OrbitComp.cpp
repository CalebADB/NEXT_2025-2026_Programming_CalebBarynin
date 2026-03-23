#include "OrbitComp.h"

namespace ge
{
    void GOrbitComp::Initialize(float Radius, float AngularSpeed, float AngularPosition, math::MVector3 Axis)
    {
        this->Radius = Radius;
        this->AngularSpeed = AngularSpeed;
        this->AngularPosition = AngularPosition;
        this->Axis = Axis;

        RadialOrigin = math::MVector3(-Axis.Y, Axis.X, 0).GetNormalized();
    }
    void GOrbitComp::Update(float deltaTime)
    {
        AngularPosition += AngularSpeed * deltaTime;
    }
    math::MVector3 GOrbitComp::GetOrbitRelPosition()
    {
        math::MVector3 RadialPosition = RadialOrigin.GetRotatedBy(math::MQuaternion::FromAxisAngle(Axis, AngularPosition)) * Radius;

        return RadialPosition;
    }
    math::MQuaternion GOrbitComp::GetOrbitRelRotation()
    {
        return math::MQuaternion::Identity(); // math::MQuaternion::FromAxisAngle(Axis, AngularPosition);
    }
};
