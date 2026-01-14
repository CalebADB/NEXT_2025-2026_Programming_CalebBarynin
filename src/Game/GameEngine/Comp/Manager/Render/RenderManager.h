#ifndef _GRENDERMANAGERCOMP_H
#define _GRENDERMANAGERCOMP_H

#include "GameEngine/Comp/Manager/Manager.h"

#include "GameEngine/Comp/Scene/Camera/CameraComp.h"
#include "GameEngine/Comp/Scene/Mesh/MeshComp.h"
#include "GameEngine/Comp/Scene/Mesh/SphereMeshComp.h"

namespace ge
{
	struct FOccludedMeshData
	{
		GMeshComp* MeshComp = nullptr;
		float MeshZValue = 0.0f;
		math::MVector2 ScreenMin = math::MVector2::ZeroVector();
		math::MVector2 ScreenMax = math::MVector2::ZeroVector();
	};

	class GRenderManagerComp : public GManagerComp
	{
	private:
		std::list<GMeshComp*> MeshComps;
		std::vector<FOccludedMeshData> FrameOccludedMeshDatas;
		GCameraComp* GameCameraComp = nullptr;

		float PulseSpeed = 2;
		float PulseInterval = 2;
		float Pulse1 = 0;

		math::MVector3 NorthPole = math::MVector3::UpVector() * 150.0f;
		math::MQuaternion PlanetRotation = math::MQuaternion::Identity();

		math::MMatrix4x4 ViewMatrix;
		math::MMatrix4x4 ProjectionMatrix;

	public:
		GRenderManagerComp(const std::string& Name)
			:
			GManagerComp(Name)
		{
		}

		virtual void Begin();

	protected:
		virtual void Update(float deltaTime);
	public:
		void AssignGameCamera(GCameraComp* CameraComp);

		void AddMeshComp(GMeshComp* MeshComp);
		void RemoveMeshComp(GMeshComp* MeshComp);

		void BuildMatrices();
		void PostProcess();

		math::MMatrix4x4 GetViewMatrix() const;
		math::MMatrix4x4 GetProjectionMatrix() const;

	private:
		math::MMatrix4x4 BuildProjectionMatrix();
		void DrawXAtPosition(float X, float Y);
		void DrawCircleAtPosition(float X, float Y, float Radius);
		void DrawBounds(float MinX, float MinY, float MaxX, float MaxY, math::MVector3 Color);
		void DrawTriangle(math::MVector3 PointA, math::MVector3 PointB, math::MVector3 PointC, math::MVector3 Color);
		void AddOccludedMeshData(GMeshComp* MeshComp);
	};
};

#endif //_GRENDERMANAGERCOMP_H