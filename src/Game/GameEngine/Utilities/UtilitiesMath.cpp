#include "UtilitiesMath.h"

namespace ge
{
    namespace math
    {
        MVector2 MVector2::operator+(const MVector2& Vector2) const
        {
            return MVector2(X + Vector2.X, Y + Vector2.Y);
        }
        MVector2 MVector2::operator-(const MVector2& Vector2) const
        {
            return MVector2(X - Vector2.X, Y - Vector2.Y);
        }
        MVector2 MVector2::operator*(const float& Factor) const
        {
            return MVector2(X * Factor, Y * Factor);
        }
        MVector2 MVector2::operator/(const float& Factor) const
        {
            return MVector2(X / Factor, Y / Factor);
        }

        MVector3 MVector3::operator+(const MVector3& Vector2) const
        {
            // Single Input Vector
            if (!IsValid(Vector2))
            {
                debug::Output(debug::EOutputType::Math, "Error: operator+ input invalid");
            }

            return MVector3(X + Vector2.X, Y + Vector2.Y, Z + Vector2.Z);
        }
        MVector3 MVector3::operator-(const MVector3& Vector2) const
        {
            // Single Input Vector
            if (!IsValid(Vector2))
            {
                debug::Output(debug::EOutputType::Math, "Error: operator- input invalid");
            }

            return MVector3(X - Vector2.X, Y - Vector2.Y, Z - Vector2.Z);
        }
        MVector3 MVector3::operator*(const float& Factor) const
        {
            // Single Input float
            if (std::isnan(Factor))
            {
                debug::Output(debug::EOutputType::Math, "Error: operator* input invalid");
            }

            return MVector3(X * Factor, Y * Factor, Z * Factor);
        }
        MVector3 MVector3::operator/(const float& Factor) const
        {
            // Single Input float
            if (0 == Factor)
            {
                debug::Output(debug::EOutputType::Math, "Error: operator/ input invalid");
            }

            return MVector3(X / Factor, Y / Factor, Z / Factor);
        }
        float MVector3::GetMagnitude() const
        {
            return sqrt(X * X + Y * Y + Z * Z);
        }
        MVector3 MVector3::GetNormalized() const
        {
            // This Vector
            if (!IsValid(*this))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetNormalized this vector invalid");
            }

            // This Output Vector
            if (!IsValid(MVector3(X, Y, Z) / GetMagnitude()))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetNormalized Output invalid");
            }

            return MVector3(X, Y, Z) / GetMagnitude();
        }
        MVector3 MVector3::GetRotatedBy(const MQuaternion& Quaternion2) const
        {
            // Single Input Quaternion
            if (!MQuaternion::IsValid(Quaternion2))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetRotatedBy input invalid");
            }

            // This Vector
            if (!IsValid(*this))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetRotatedBy this vector invalid");
            }

            if (IsZeroVector(*this))
            {
                return ZeroVector();
            }

            MQuaternion Quaternion1(0, X, Y, Z);
            MQuaternion ResultQuaternion = Quaternion2 * Quaternion1 * Quaternion2.GetConjugate();
            if (!MVector3::IsValid(MQuaternion::ToEuler(ResultQuaternion)))
            {
                debug::Output(debug::EOutputType::Math, "Error: ResultQuaternion is invalid");
            }
            return MVector3(ResultQuaternion.X, ResultQuaternion.Y, ResultQuaternion.Z) * GetMagnitude();
        }
        MVector3 MVector3::GetStretchedBy(const MVector3& Vector2) const
        {
            // Single Input Vector
            if (!IsValid(Vector2))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetStretchedBy input invalid");
            }

            return MVector3(X * Vector2.X, Y * Vector2.Y, Z * Vector2.Z);
        }
        MVector3 MVector3::GetCrossProduct(const MVector3& Vector2) const
        {
            // Single Input Vector
            if (!IsValid(Vector2))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetCrossProduct input invalid");
            }

            return MVector3(
                Y * Vector2.Z - Z * Vector2.Y,
                Z * Vector2.X - X * Vector2.Z,
                X * Vector2.Y - Y * Vector2.X
            );
        }
        void MVector3::TransformPosition(const MMatrix4x4& Matrix)
        {
            // This Vector
            if (!IsValid(*this))
            {
                debug::Output(debug::EOutputType::Math, "Error: TransformPosition this vector invalid");
            }

            // Calculate the transformed position without the perspective divide
            float NewX = X * Matrix.Array[0][0] + Y * Matrix.Array[1][0] + Z * Matrix.Array[2][0] + Matrix.Array[3][0];
            float NewY = X * Matrix.Array[0][1] + Y * Matrix.Array[1][1] + Z * Matrix.Array[2][1] + Matrix.Array[3][1];
            float NewZ = X * Matrix.Array[0][2] + Y * Matrix.Array[1][2] + Z * Matrix.Array[2][2] + Matrix.Array[3][2];
            float NewW = X * Matrix.Array[0][3] + Y * Matrix.Array[1][3] + Z * Matrix.Array[2][3] + Matrix.Array[3][3];

            // Updating the vector's components
            X = NewX;
            Y = NewY;
            Z = NewZ;

            // This Vector
            if (!IsValid(*this))
            {
                debug::Output(debug::EOutputType::Math, "Error: TransformPosition this vector invalid");
            }
        }
        MMatrix4x4 MMatrix4x4::CreateViewMatrix(const MVector3& CamPosition, const MVector3& TargetPosition, const MVector3& UpVector)
        {
            // Multi Input Vector
            if (!MVector3::IsValid(CamPosition) ||
                !MVector3::IsValid(TargetPosition) ||
                !MVector3::IsValid(UpVector))
            {
                debug::Output(debug::EOutputType::Math, "Error: CreateViewMatrix input invalid");
            }

            // Calculate the forward direction (normalized)
            MVector3 Forward = (CamPosition - TargetPosition).GetNormalized();

            // Calculate the right vector (normalized)
            MVector3 Right = Forward.GetCrossProduct(UpVector).GetNormalized();

            // Recalculate the up vector (normalized)
            MVector3 Up = Right.GetCrossProduct(Forward);

            // Constructing the view Matrix
            MMatrix4x4 ViewMatrix;

            ViewMatrix.Array[0][0] = Right.X;
            ViewMatrix.Array[1][0] = Right.Y;
            ViewMatrix.Array[2][0] = Right.Z;
            ViewMatrix.Array[3][0] = -MVector3::CalcDotProduct(Right, CamPosition);

            ViewMatrix.Array[0][1] = Up.X;
            ViewMatrix.Array[1][1] = Up.Y;
            ViewMatrix.Array[2][1] = Up.Z;
            ViewMatrix.Array[3][1] = -MVector3::CalcDotProduct(Up, CamPosition);

            ViewMatrix.Array[0][2] = -Forward.X;
            ViewMatrix.Array[1][2] = -Forward.Y;
            ViewMatrix.Array[2][2] = -Forward.Z;
            ViewMatrix.Array[3][2] = MVector3::CalcDotProduct(Forward, CamPosition);

            ViewMatrix.Array[0][3] = 0;
            ViewMatrix.Array[1][3] = 0;
            ViewMatrix.Array[2][3] = 0;
            ViewMatrix.Array[3][3] = 1;

            return ViewMatrix;
        }

        MMatrix4x4 MMatrix4x4::CreatePerspectiveProjectionMatrix(float FOV, float AspectRatio, float NearPlane, float FarPlane)
        {
            MMatrix4x4 Matrix;
            float TanHalfFOV = tan(FOV / 2.0f * M_DEG_TO_RAD);

            Matrix.Array[0][0] = 1.0f / (AspectRatio * TanHalfFOV);
            Matrix.Array[1][1] = 1.0f / TanHalfFOV;
            Matrix.Array[2][2] = -(FarPlane + NearPlane) / (FarPlane - NearPlane);
            Matrix.Array[2][3] = -1.0f;
            Matrix.Array[3][2] = -(2.0f * FarPlane * NearPlane) / (FarPlane - NearPlane);

            return Matrix;
        }
        MMatrix4x4 MMatrix4x4::CreateOrthographicProjectionMatrix(float Left, float Right, float Bottom, float Top, float NearPlane, float FarPlane)
        {
            MMatrix4x4 Matrix;

            // Set the diagonal elements based on the orthographic projection formula
            Matrix.Array[0][0] = 2.0f / (Right - Left);
            Matrix.Array[1][1] = 2.0f / (Top - Bottom);
            Matrix.Array[2][2] = -2.0f / (FarPlane - NearPlane);

            // Set the translation components
            Matrix.Array[3][0] = -(Right + Left) / (Right - Left);
            Matrix.Array[3][1] = -(Top + Bottom) / (Top - Bottom);
            Matrix.Array[3][2] = -(FarPlane + NearPlane) / (FarPlane - NearPlane);

            // Set the last diagonal element to 1
            Matrix.Array[3][3] = 1.0f;

            // Zero out the rest for safety (not strictly necessary as they should already be zero)
            Matrix.Array[0][1] = Matrix.Array[0][2] = Matrix.Array[0][3] = 0.0f;
            Matrix.Array[1][0] = Matrix.Array[1][2] = Matrix.Array[1][3] = 0.0f;
            Matrix.Array[2][0] = Matrix.Array[2][1] = Matrix.Array[2][3] = 0.0f;

            return Matrix;
        }
        MMatrix4x4 MMatrix4x4::operator*(const MMatrix4x4& Other) const
        {
            MMatrix4x4 Result;

            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) {
                    Result.Array[i][j] = Array[i][0] * Other.Array[0][j] +
                        Array[i][1] * Other.Array[1][j] +
                        Array[i][2] * Other.Array[2][j] +
                        Array[i][3] * Other.Array[3][j];
                }
            }

            return Result;
        }

        MQuaternion MQuaternion::FromAxisAngle(const MVector3& Axis, float Angle)
        {
            // Single Input Vector
            if (!MVector3::IsValid(Axis))
            {
                debug::Output(debug::EOutputType::Math, "Error: FromAxisAngle input invalid");
            }

            if (Axis.GetMagnitude() > 1.01f
                ||
                Axis.GetMagnitude() < 0.99f)
            {
                debug::Output(debug::EOutputType::Math, "FromAxisAngle not normalized: (%.2f, %.2f, %.2f)", Axis.X, Axis.Y, Axis.Z);

            }
            float HalfAngle = Angle / 2;
            float S = sin(HalfAngle);
            return MQuaternion(cos(HalfAngle), Axis.X * S, Axis.Y * S, Axis.Z * S);
        }

        float MQuaternion::GetAngle(const MQuaternion& Quaternion)
        {
            if (!IsValid(Quaternion))
            {
                debug::Output(debug::EOutputType::Math, "Error: GetAngle input invalid");
            }

            float VectorMagnitude = sqrt(Quaternion.X * Quaternion.X +
                Quaternion.Y * Quaternion.Y +
                Quaternion.Z * Quaternion.Z);

            return 2.0f * atan2(VectorMagnitude, Quaternion.W);
        }

        MMatrix4x4 MQuaternion::ToMatrix(const MQuaternion& Quaternion)
        {
            // Single Input Quaternion
            if (!MQuaternion::IsValid(Quaternion))
            {
                debug::Output(debug::EOutputType::Math, "Error: ToMatrix input invalid");
            }

            MMatrix4x4 Matrix;

            Matrix.Array[0][0] = 1 - 2 * Quaternion.Y * Quaternion.Y - 2 * Quaternion.Z * Quaternion.Z;
            Matrix.Array[0][1] = 2 * Quaternion.X * Quaternion.Y - 2 * Quaternion.Z * Quaternion.W;
            Matrix.Array[0][2] = 2 * Quaternion.X * Quaternion.Z + 2 * Quaternion.Y * Quaternion.W;
            Matrix.Array[0][3] = 0;

            Matrix.Array[1][0] = 2 * Quaternion.X * Quaternion.Y + 2 * Quaternion.Z * Quaternion.W;
            Matrix.Array[1][1] = 1 - 2 * Quaternion.X * Quaternion.X - 2 * Quaternion.Z * Quaternion.Z;
            Matrix.Array[1][2] = 2 * Quaternion.Y * Quaternion.Z - 2 * Quaternion.X * Quaternion.W;
            Matrix.Array[1][3] = 0;

            Matrix.Array[2][0] = 2 * Quaternion.X * Quaternion.Z - 2 * Quaternion.Y * Quaternion.W;
            Matrix.Array[2][1] = 2 * Quaternion.Y * Quaternion.Z + 2 * Quaternion.X * Quaternion.W;
            Matrix.Array[2][2] = 1 - 2 * Quaternion.X * Quaternion.X - 2 * Quaternion.Y * Quaternion.Y;
            Matrix.Array[2][3] = 0;

            Matrix.Array[3][0] = 0;
            Matrix.Array[3][1] = 0;
            Matrix.Array[3][2] = 0;
            Matrix.Array[3][3] = 1;

            return Matrix;
        }
        MQuaternion MQuaternion::FromMatrix(const MMatrix4x4& Matrix)
        {
            float Trace = Matrix.Array[0][0] + Matrix.Array[1][1] + Matrix.Array[2][2];

            if (Trace > 0) {
                float S = sqrt(Trace + 1.0) * 2; // S=4*qw 
                return MQuaternion(
                    0.25 * S,
                    (Matrix.Array[2][1] - Matrix.Array[1][2]) / S,
                    (Matrix.Array[0][2] - Matrix.Array[2][0]) / S,
                    (Matrix.Array[1][0] - Matrix.Array[0][1]) / S
                );
            }
            else if ((Matrix.Array[0][0] > Matrix.Array[1][1]) && (Matrix.Array[0][0] > Matrix.Array[2][2])) {
                float S = sqrt(1.0 + Matrix.Array[0][0] - Matrix.Array[1][1] - Matrix.Array[2][2]) * 2; // S=4*qx 
                return MQuaternion(
                    (Matrix.Array[2][1] - Matrix.Array[1][2]) / S,
                    0.25 * S,
                    (Matrix.Array[0][1] + Matrix.Array[1][0]) / S,
                    (Matrix.Array[0][2] + Matrix.Array[2][0]) / S
                );
            }
            else if (Matrix.Array[1][1] > Matrix.Array[2][2]) {
                float S = sqrt(1.0 + Matrix.Array[1][1] - Matrix.Array[0][0] - Matrix.Array[2][2]) * 2; // S=4*qy
                return MQuaternion(
                    (Matrix.Array[0][2] - Matrix.Array[2][0]) / S,
                    (Matrix.Array[0][1] + Matrix.Array[1][0]) / S,
                    0.25 * S,
                    (Matrix.Array[1][2] + Matrix.Array[2][1]) / S
                );
            }
            else {
                float S = sqrt(1.0 + Matrix.Array[2][2] - Matrix.Array[0][0] - Matrix.Array[1][1]) * 2; // S=4*qz
                return MQuaternion(
                    (Matrix.Array[1][0] - Matrix.Array[0][1]) / S,
                    (Matrix.Array[0][2] + Matrix.Array[2][0]) / S,
                    (Matrix.Array[1][2] + Matrix.Array[2][1]) / S,
                    0.25 * S
                );
            }
        }
        MVector3 MQuaternion::ToEuler(const MQuaternion& Quaternion)
        {
            // Single Input Quaternion
            if (!IsValid(Quaternion))
            {
                debug::Output(debug::EOutputType::Math, "Error: ToEuler input invalid");
            }

            MVector3 Euler = MVector3::ZeroVector();

            // Roll (x-axis rotation)
            float sinr_cosp = 2 * (Quaternion.W * Quaternion.X + Quaternion.Y * Quaternion.Z);
            float cosr_cosp = 1 - 2 * (Quaternion.X * Quaternion.X + Quaternion.Y * Quaternion.Y);
            Euler.X = atan2(sinr_cosp, cosr_cosp);

            // Pitch (y-axis rotation)
            float sinp = 2 * (Quaternion.W * Quaternion.Y - Quaternion.Z * Quaternion.X);
            if (abs(sinp) >= 1)
                Euler.Y = copysign(M_PI / 2, sinp); // use 90 degrees if out of range
            else
                Euler.Y = asin(sinp);

            // Yaw (z-axis rotation)
            float siny_cosp = 2 * (Quaternion.W * Quaternion.Z + Quaternion.X * Quaternion.Y);
            float cosy_cosp = 1 - 2 * (Quaternion.Y * Quaternion.Y + Quaternion.Z * Quaternion.Z);
            Euler.Z = atan2(siny_cosp, cosy_cosp);

            return Euler;
        }
        MQuaternion MQuaternion::FromEuler(const MVector3& Euler)
        {
            float Roll = Euler.X;
            float Pitch = Euler.Y;
            float Yaw = Euler.Z;

            float CR = cos(Roll * 0.5);
            float SR = sin(Roll * 0.5);
            float CP = cos(Pitch * 0.5);
            float SP = sin(Pitch * 0.5);
            float CY = cos(Yaw * 0.5);
            float SY = sin(Yaw * 0.5);

            return MQuaternion(
                CR * CP * CY + SR * SP * SY,
                SR * CP * CY - CR * SP * SY,
                CR * SP * CY + SR * CP * SY,
                CR * CP * SY - SR * SP * CY
            );
        }

        MQuaternion MQuaternion::RotationFromVectorToVector(const MVector3& Vector1, const MVector3& Vector2)
        {
            MVector3 NewVector1 = Vector1.GetNormalized();
            MVector3 NewVector2 = Vector2.GetNormalized();

            float Dot = MVector3::CalcDotProduct(NewVector1, NewVector2);

            // Check if vectors are parallel or opposite
            if (Dot > 0.999999) {
                // Vectors are parallel
                return MQuaternion::Identity();
            }
            else if (Dot < -0.999999) {
                // Vectors are opposite, find orthogonal vector for axis
                MVector3 Axis = MVector3::UpVector().GetCrossProduct(NewVector1);
                if (Axis.GetMagnitude() < 0.000001) // Check if they are collinear
                    Axis = MVector3::OneVector().GetCrossProduct(NewVector1);

                return MQuaternion::FromAxisAngle(Axis.GetNormalized(), M_DEG180);
            }

            float S = sqrt((1 + Dot) * 2);
            float Inverse = 1 / S;

            MVector3 C = NewVector1.GetCrossProduct(NewVector2);

            return MQuaternion(
                S * 0.5f,
                C.X * Inverse,
                C.Y * Inverse,
                C.Z * Inverse
            );
        }

        MQuaternion MQuaternion::GetNormalized() const
        {
            float Norm = GetNorm();
            return MQuaternion(W / Norm, X / Norm, Y / Norm, Z / Norm);
        }
        float MQuaternion::GetNorm() const
        {
            return sqrt(W * W + X * X + Y * Y + Z * Z);
        }
        MQuaternion MQuaternion::operator*(const MQuaternion& Quaternion2) const
        {
            // Single Input Quaternion
            if (!IsValid(Quaternion2))
            {
                debug::Output(debug::EOutputType::Math, "Error: operator* input invalid");
            }

            return MQuaternion(
                W * Quaternion2.W - X * Quaternion2.X - Y * Quaternion2.Y - Z * Quaternion2.Z,
                W * Quaternion2.X + X * Quaternion2.W + Y * Quaternion2.Z - Z * Quaternion2.Y,
                W * Quaternion2.Y - X * Quaternion2.Z + Y * Quaternion2.W + Z * Quaternion2.X,
                W * Quaternion2.Z + X * Quaternion2.Y - Y * Quaternion2.X + Z * Quaternion2.W
            ).GetNormalized();
        }
        MQuaternion MQuaternion::operator-(const MQuaternion& Quaternion2) const
        {
            // Single Input Quaternion
            if (!IsValid(Quaternion2))
            {
                debug::Output(debug::EOutputType::Math, "Error: operator* input invalid");
            }

            return MQuaternion(W - Quaternion2.W, X - Quaternion2.X, Y - Quaternion2.Y, Z - Quaternion2.Z);
        }
        MQuaternion MQuaternion::GetConjugate() const
        {
            return MQuaternion(W, -X, -Y, -Z);
        }
        MQuaternion MQuaternion::GetInverse() const
        {
            float Normal = W * W + X * X + Y * Y + Z * Z;
            if (Normal > 0.0)
            {
                float InverseNormal = 1.0 / Normal;
                return MQuaternion(W * InverseNormal, -X * InverseNormal, -Y * InverseNormal, -Z * InverseNormal);
            }
            return MQuaternion(0, 0, 0, 0); // Return zero quaternion if norm is zero
        }

        MTransformData MTransformData::GetRelativeTransform(const MTransformData& ParentGlobal, const MTransformData& ChildGlobal)
        {
            // 1. Handle Scale (Child Scale relative to Parent Scale)
            // Avoid division by zero
            MVector3 RelativeScale = MVector3(
                (ParentGlobal.Scale.X != 0.0f) ? ChildGlobal.Scale.X / ParentGlobal.Scale.X : 1.0f,
                (ParentGlobal.Scale.Y != 0.0f) ? ChildGlobal.Scale.Y / ParentGlobal.Scale.Y : 1.0f,
                (ParentGlobal.Scale.Z != 0.0f) ? ChildGlobal.Scale.Z / ParentGlobal.Scale.Z : 1.0f
            );

            // 2. Handle Rotation (Un-rotate Child Rotation by Parent Rotation)
            // LocalRot = ParentInverse * Child
            MQuaternion InverseParentRot = ParentGlobal.Rotation.GetInverse();
            MQuaternion RelativeRotation = InverseParentRot * ChildGlobal.Rotation;

            // 3. Handle Position (The Vector from Parent to Child, un-rotated into Local Space)
            MVector3 DistanceVector = ChildGlobal.Position - ParentGlobal.Position;

            // Rotate the distance vector INTO the parent's local space
            MVector3 UnrotatedDist = DistanceVector.GetRotatedBy(InverseParentRot);

            // Apply Inverse Scale to position
            MVector3 RelativePosition = MVector3(
                (ParentGlobal.Scale.X != 0.0f) ? UnrotatedDist.X / ParentGlobal.Scale.X : UnrotatedDist.X,
                (ParentGlobal.Scale.Y != 0.0f) ? UnrotatedDist.Y / ParentGlobal.Scale.Y : UnrotatedDist.Y,
                (ParentGlobal.Scale.Z != 0.0f) ? UnrotatedDist.Z / ParentGlobal.Scale.Z : UnrotatedDist.Z
            );

            return MTransformData(RelativePosition, RelativeRotation, RelativeScale);
        }

        //// FIX THIS FUNCTION:
        //MTransformData MTransformData::TransformedBy(const MTransformData& LocalTransformData) const
        //{
        //    // 1. Scale the local position by the Parent's (this) Scale
        //    MVector3 ScaledLocalPos = MVector3(
        //        LocalTransformData.Position.X * Scale.X,
        //        LocalTransformData.Position.Y * Scale.Y,
        //        LocalTransformData.Position.Z * Scale.Z
        //    );

        //    // 2. Rotate the result by the Parent's (this) Rotation
        //    MVector3 RotatedLocalPos = ScaledLocalPos.GetRotatedBy(Rotation);

        //    // 3. Add to Parent's (this) Position
        //    MVector3 FinalPosition = Position + RotatedLocalPos;

        //    // 4. Combine Rotations
        //    MQuaternion FinalRotation = Rotation * LocalTransformData.Rotation;

        //    // 5. Combine Scales
        //    MVector3 FinalScale = MVector3(
        //        Scale.X * LocalTransformData.Scale.X,
        //        Scale.Y * LocalTransformData.Scale.Y,
        //        Scale.Z * LocalTransformData.Scale.Z
        //    );

        //    return MTransformData(
        //        FinalPosition,
        //        FinalRotation,
        //        FinalScale
        //    );
        //}

        MTransformData MTransformData::TransformedBy(const MTransformData& TransformData) const
        {
            if (true)
            {
                // 1. Scale the local positiony the Parent's (this) Scale
                MVector3 ScaledLocalPos = MVector3(
                    TransformData.Position.X * Scale.X,
                    TransformData.Position.Y * Scale.Y,
                    TransformData.Position.Z * Scale.Z
                );

                if (!MVector3::IsValid(ScaledLocalPos))
                {
                    debug::Output(debug::EOutputType::Math, "Error: ScaledLocalPos is invalid");
                }

                MVector3 RotatedLocalPos = ScaledLocalPos;
                if (!MVector3::IsZeroVector(TransformData.Position))
                {
                    RotatedLocalPos = ScaledLocalPos.GetRotatedBy(Rotation);
                }
                if (!MVector3::IsValid(RotatedLocalPos))
                {
                    debug::Output(debug::EOutputType::Math, "Error: RotatedLocalPos is invalid");
                }

                MVector3 FinalPosition = Position + RotatedLocalPos;
                if (!MVector3::IsValid(FinalPosition))
                {
                    debug::Output(debug::EOutputType::Math, "Error: FinalPosition is invalid");
                }

                MQuaternion FinalRotation = Rotation * TransformData.Rotation;
                if (!MVector3::IsValid(MQuaternion::ToEuler(FinalRotation)))
                {
                    debug::Output(debug::EOutputType::Math, "Error: FinalPosition is invalid");
                }

                MVector3 FinalScale = MVector3(
                    Scale.X * TransformData.Scale.X,
                    Scale.Y * TransformData.Scale.Y,
                    Scale.Z * TransformData.Scale.Z
                );
                if (!MVector3::IsValid(FinalScale))
                {
                    debug::Output(debug::EOutputType::Math, "Error: FinalScale is invalid");
                }

                return MTransformData(
                    FinalPosition,
                    FinalRotation,
                    FinalScale
                );

            }

            return MTransformData(
                Position + TransformData.Position,
                Rotation * TransformData.Rotation,
                MVector3(Scale.X * TransformData.Scale.X, Scale.Y * TransformData.Scale.Y, Scale.Z * TransformData.Scale.Z)
            );
        }

        void MTransformData::Translate(MVector3 Displacement)
        {
            // Single Input Vector
            if (!MVector3::IsValid(Displacement))
            {
                debug::Output(debug::EOutputType::Math, "Error: Translate input invalid");
            }

            Position = Position + Displacement;
        }
        void MTransformData::Rotate(MQuaternion Displacement)
        {
            // Single Input Quaternion
            if (!MQuaternion::IsValid(Displacement))
            {
                debug::Output(debug::EOutputType::Math, "Error: Rotate input invalid");
            }

            Rotation = Rotation * Displacement;
        }
        void MTransformData::Stretch(MVector3 Displacement)
        {
            // Single Input Vector
            if (!MVector3::IsValid(Displacement))
            {
                debug::Output(debug::EOutputType::Math, "Error: Stretch input invalid");
            }

            Scale.X *= Displacement.X;
            Scale.Y *= Displacement.Y;
            Scale.Z *= Displacement.Z;
        }
        void MTransformData::StretchUniform(float Displacement)
        {
            // Single Input float
            if (std::isnan(Displacement))
            {
                debug::Output(debug::EOutputType::Math, "Error: StretchUniform input invalid");
            }

            Scale = Scale * Displacement;
        }
    }
};
