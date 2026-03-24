#ifndef _UTILITIESMATH_H
#define _UTILITIESMATH_H

#include <cmath>

#include "UtilitiesDebug.h"

namespace ge
{
    enum struct ECollisionMask
    {
        Bluey,
        BlueyPlanet,
        Pinky,
        Null
    };

    namespace math
    {

        static float M_PI = 3.14159265;
        static float M_DEG360 = M_PI * 2;
        static float M_DEG270 = M_PI * 3 / 4;
        static float M_DEG180 = M_PI;
        static float M_DEG90 = M_PI / 2;
        static float M_DEG45 = M_PI / 4;
        static float M_DEG_TO_RAD = M_DEG180 / 180;

        class MMatrix4x4;
        class MQuaternion;

        static float Square(float Base) { return Base * Base; };

        class MVector2
        {
        public:
            float X;
            float Y;

            MVector2(float X, float Y)
                :
                X(X), Y(Y)
            {
            }

            static MVector2 ZeroVector() { return MVector2(0, 0); }

            MVector2 operator+(const MVector2& Vector2) const;
            MVector2 operator-(const MVector2& Vector2) const;
            MVector2 operator*(const float& Factor) const;
            MVector2 operator/(const float& Factor) const;
        };

        class MVector3
        {
        public:
            float X;
            float Y;
            float Z;

            MVector3(float X, float Y, float Z)
                :
                X(X), Y(Y), Z(Z)
            {
            }

            static MVector3 ZeroVector() { return MVector3(0, 0, 0); }
            static MVector3 OneVector() { return MVector3(1, 1, 1); }
            static MVector3 UpVector() { return MVector3(0, 1, 0); }
            static MVector3 DownVector() { return MVector3(0, -1, 0); }
            static MVector3 RightVector() { return MVector3(1, 0, 0); }
            static MVector3 LeftVector() { return MVector3(-1, 0, 0); }
            static MVector3 ForwardVector() { return MVector3(0, 0, 1); }
            static MVector3 BackwardVector() { return MVector3(0, 0, -1); }

            static MVector3 GetColorRGB(float R, float G, float B) { return MVector3(R / 255.0f, G / 255.0f, B / 255.0f); }
            static MVector3 GetColorDebugCollider() { return MVector3::GetColorRGB(255, 0, 255); }
            static MVector3 GetColorMagenta() { return MVector3::GetColorRGB(255, 0, 255); }
            static MVector3 GetColorWhite() { return MVector3::GetColorRGB(255, 255, 240); }
            static MVector3 GetColorRed() { return MVector3::GetColorRGB(245, 5, 25); }
            static MVector3 GetColorYellow() { return MVector3::GetColorRGB(255, 255, 0); }
            static MVector3 GetColorYellowKhaki() { return MVector3::GetColorRGB(240, 230, 140); }
            static MVector3 GetColorGreen() { return MVector3::GetColorRGB(20, 255, 60); }
            static MVector3 GetColorDarkGreen() { return MVector3::GetColorRGB(12, 111, 16); }
            static MVector3 GetColorCyan() { return MVector3::GetColorRGB(0, 255, 255); }
            static MVector3 GetColorGold() { return MVector3::GetColorRGB(212, 175, 55); }
            static MVector3 GetColorDarkGold() { return MVector3::GetColorRGB(153, 101, 21); }
            static MVector3 GetColorRosyBrown() { return MVector3::GetColorRGB(188, 143, 143); }
            static MVector3 GetColorBackground() { return MVector3(0.12f, 0.06f, 0.2f); }
            static MVector3 GetColorBackgroundBorder() { return MVector3(0.2f, 0.12f, 0.8f); }
            static MVector3 GetColorFrameBackground() { return MVector3(0.2f, 0.4f, 0.3f); }
            static MVector3 GetColorFrameBackgroundBorder() { return MVector3(0.06f, 0.2f, 0.2f); }
            static MVector3 GetColorText() { return MVector3(0.0f, 0.06f, 0.1f); }
            static MVector3 GetColorWinBackground() { return GetColorGold(); }
            static MVector3 GetColorWinBackgroundBorder() { return GetColorDarkGold(); }

            //Bluey
            static MVector3 GetColorMrBluey() { return MVector3::GetColorRGB(4, 106, 150); }
            static MVector3 GetColorBlueyBullet() { return MVector3::GetColorRGB(0, 190, 220); }
            static MVector3 GetColorBlueyBlaster() { return MVector3::GetColorRGB(30, 30, 100); }
            static MVector3 GetColorBlueyGrey() { return MVector3::GetColorRGB(110, 120, 240); }

            static MVector3 GetColorBluePlanet() { return MVector3::GetColorRGB(60, 80, 220); }
            static MVector3 GetColorGreenPlanet() { return MVector3::GetColorRGB(10, 220, 160); }
            static MVector3 GetColorPurplePlanet() { return MVector3::GetColorRGB(120, 60, 240); }
            static MVector3 GetColorBrownPlanet() { return MVector3::GetColorRGB(138, 153, 123); }

            static MVector3 GetColorBlueyStore() { return MVector3::GetColorRGB(40, 150, 200); }

            //Pinky
            static MVector3 GetColorDrPinky() { return MVector3::GetColorRGB(150, 106, 4); }
            static MVector3 GetColorPinkyBullet() { return MVector3::GetColorRGB(220, 150, 60); }
            static MVector3 GetColorPinkyBlaster() { return MVector3::GetColorRGB(100, 30, 30); }
            static MVector3 GetColorPinkyGrey() { return MVector3::GetColorRGB(240, 120, 110); }

            static MVector3 GetColorColliderMask(ECollisionMask CollisionMask)
            {
                switch (CollisionMask)
                {
                case ECollisionMask::Bluey: return GetColorCyan();
                case ECollisionMask::Pinky: return GetColorYellow(); 
                case ECollisionMask::Null: return GetColorMagenta(); 
                }

                return GetColorMagenta();
            }
            


            static MVector3 GetInverse(MVector3 V) { return MVector3(-V.X, -V.Y, -V.Z); }
            static float CalcDotProduct(const MVector3& Vector1, const MVector3& Vector2)
            {
                // Multi Input Vector
                if (!IsValid(Vector1) ||
                    !IsValid(Vector2))
                {
                    debug::Output(debug::EOutputType::Math, "Error: CalcDotProduct input invalid");
                }
                
                return Vector1.X * Vector2.X + Vector1.Y * Vector2.Y + Vector1.Z * Vector2.Z;
            }
            static bool IsZeroVector(const MVector3& Vector)
            {
                // Single Input Vector
                if (!IsValid(Vector))
                {
                    debug::Output(debug::EOutputType::Math, "Error: IsZeroVector input invalid");
                }

                if (Vector.X != 0.0f ||
                    Vector.Y != 0.0f ||
                    Vector.Z != 0.0f)
                {
                    return false;
                }

                return true;
            }
            static bool IsZeroVectorWithTolerance(const MVector3& Vector, float Tolerance = 0.001f)
            {
                // Single Input Vector
                if (!IsValid(Vector))
                {
                    debug::Output(debug::EOutputType::Math, "Error: IsZeroVectorWithTolerance input invalid");
                }

                if ((Vector.X <= -Tolerance || Tolerance <= Vector.X) ||
                    (Vector.Y <= -Tolerance || Tolerance <= Vector.Y) ||
                    (Vector.Z <= -Tolerance || Tolerance <= Vector.Z))
                {
                    return false;
                }

                return true;
            }

            static bool IsOnSameSideAsNormal(const MVector3& Vector, const MVector3& PlaneNormal)
            {
                // Multi Input Vector
                if (!IsValid(Vector) ||
                    !IsValid(PlaneNormal))
                {
                    debug::Output(debug::EOutputType::Math, "Error: IsOnSameSideAsNormal input invalid");
                }

                float dotProduct = CalcDotProduct(Vector, PlaneNormal);
                return dotProduct >= 0;
            }
            static MVector3 ProjectOntoPlane(const MVector3& Vector, const MVector3& PlaneNormal)
            {
                // Multi Input Vector
                if (!IsValid(Vector) ||
                    !IsValid(PlaneNormal))
                {
                    debug::Output(debug::EOutputType::Math, "Error: ProjectOntoPlane input invalid");
                }

                float DotProduct = CalcDotProduct(Vector, PlaneNormal);
                float NormalMagnitudeSquared = CalcDotProduct(PlaneNormal, PlaneNormal);
                MVector3 Projection = PlaneNormal * (DotProduct / NormalMagnitudeSquared);
                return Vector - Projection;
            }
            static bool IsValid(const MVector3& Vector)
            {
                if (std::isnan(Vector.X)
                    ||
                    std::isnan(Vector.Y)
                    ||
                    std::isnan(Vector.Z))
                {
                    return false;
                }

                return true;
            }

            // Helper function to calculate the dot product of two vectors
            MVector3 operator+(const MVector3& Vector2) const;
            MVector3 operator-(const MVector3& Vector2) const;
            MVector3 operator*(const float& Factor) const;
            MVector3 operator/(const float& Factor) const;


            float GetMagnitude() const;
            MVector3 GetNormalized() const;
            MVector3 GetRotatedBy(const MQuaternion& Quaternion) const;
            MVector3 GetStretchedBy(const MVector3& Vector2) const;
            MVector3 GetCrossProduct(const MVector3& Vector2) const;
            void TransformPosition(const MMatrix4x4& Matrix);
        };

        class MMatrix4x4
        {
        public:
            float Array[4][4] = { {0} };

            const float* Data() const { return &Array[0][0]; }

            static MMatrix4x4 CreateViewMatrix(const MVector3& CamPosition, const MVector3& TargetPosition, const MVector3& UpVector);
            static MMatrix4x4 CreatePerspectiveProjectionMatrix(float FOV, float AspectRatio, float NearPlane, float FarPlane);
            static MMatrix4x4 CreateOrthographicProjectionMatrix(float Left, float Right, float Bottom, float Top, float NearPlane, float FarPlane);

            MMatrix4x4 operator*(const MMatrix4x4& Matrix2) const;
        };


        class MQuaternion {
        public:
            float W;
            float X;
            float Y;
            float Z;

            MQuaternion(float W, float X, float Y, float Z)
                :
                W(W), X(X), Y(Y), Z(Z)
            {
            }

            static MQuaternion Identity() { return MQuaternion(1, 0, 0, 0); }
            static MQuaternion FromAxisAngle(const MVector3& Axis, float Angle);
            static float GetAngle(const MQuaternion& Quaternion);
            static MMatrix4x4 ToMatrix(const MQuaternion& Quatenion);
            static MQuaternion FromMatrix(const MMatrix4x4& Matrix);
            static MVector3 ToEuler(const MQuaternion& Quaternion);
            static MQuaternion FromEuler(const MVector3& Euler);
            static MQuaternion RotationFromVectorToVector(const MVector3& Vector1, const MVector3& Vector2);

            static bool IsValid(const MQuaternion& Quaternion)
            {
                if (std::isnan(Quaternion.W)
                    ||
                    std::isnan(Quaternion.X)
                    ||
                    std::isnan(Quaternion.Y)
                    ||
                    std::isnan(Quaternion.Z))
                {
                    return false;
                }

                return true;
            }

            MQuaternion GetNormalized() const;
            float GetNorm() const;
            MQuaternion operator*(const MQuaternion& Quaternion2) const;
            MQuaternion operator-(const MQuaternion& Quaternion2) const;

            MQuaternion GetConjugate() const;
            MQuaternion GetInverse() const;
        };

        class MTransformData
        {
        public:
            MVector3 Position;
            MQuaternion Rotation;
            MVector3 Scale;

            MTransformData(MVector3 Position, MQuaternion Rotation, MVector3 Scale)
                :
                Position(Position), Rotation(Rotation), Scale(Scale)
            {
            };

            static MTransformData Identity() { return MTransformData(MVector3::ZeroVector(), MQuaternion::Identity(), MVector3::OneVector()); }
            
            static MTransformData GetRelativeTransform(const MTransformData& ParentGlobal, const MTransformData& ChildGlobal);
            
            MTransformData TransformedBy(const MTransformData& TransformData) const;
            void Translate(MVector3 Displacement);
            void Rotate(MQuaternion Displacement);
            void Stretch(MVector3 Displacement);
            void StretchUniform(float Displacement);
        };
    }
};

#endif //_UTILITIESMATH_H
