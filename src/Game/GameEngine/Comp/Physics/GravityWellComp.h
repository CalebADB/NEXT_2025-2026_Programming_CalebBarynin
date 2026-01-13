#ifndef _GGRAVITYWELLCOMP_H
#define _GGRAVITYWELLCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Scene/SceneComp.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	enum struct EGravityWellType
	{
		Null,
		Sphere
	};

	class GGravityWellComp : public GSceneComp
	{
	protected:
		EGravityWellType Type = EGravityWellType::Null;

		float Strength = 0.0;

	public:
		GGravityWellComp(const std::string& Name)
			:
			GSceneComp(Name)
		{}

		virtual void Begin();
		void Initialize(float Strength);

		virtual void Destroy();

	protected:
		virtual void Update(float deltaTime);

	public:
		EGravityWellType GetType() { return Type; }

		virtual math::MVector3 GetGravityAtPosition(math::MVector3 GlobalPosition) = 0;
	};

	class GSphereGravityWellComp : public GGravityWellComp
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;

	public:
		GSphereGravityWellComp(const std::string& Name)
			:
			GGravityWellComp(Name)
		{}

		virtual void Begin();
		void Initialize(float Strength, float GravityReachRadius, math::MVector3 Color);

		virtual void RenderSceneData();

		virtual math::MVector3 GetGravityAtPosition(math::MVector3 GlobalPosition);
	};
};

#endif //_GGRAVITYWELLCOMP_H