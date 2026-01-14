#include "GravityWellComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"


namespace ge
{
	void GGravityWellComp::Begin()
	{
		GSceneComp::Begin(); 
		
		GAMEWORLD->PhysicsManagerComp->AddGravityWellComp(this);
	}
	void GGravityWellComp::Initialize(float Strength)
	{
		this->Strength = Strength;
	}

	void GGravityWellComp::Update(float deltaTime)
	{
		GSceneComp::Update(deltaTime);
	}

	void GGravityWellComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemoveGravityWellComp(this);

		GSceneComp::Destroy();
	}

	void GSphereGravityWellComp::Begin()
	{
		GGravityWellComp::Begin();

		Type = EGravityWellType::Sphere;

		SphereShapeComp = GAMEWORLD->NewComp<GSphereShapeComp>(std::string("SphereGravityWellShapeComp"));
		AttachComp(this, SphereShapeComp);
	}
	void GSphereGravityWellComp::Initialize(float Strength, float GravityReachRadius, math::MVector3 Color)
	{
		GGravityWellComp::Initialize(Strength);

		SphereShapeComp->Initialize(GravityReachRadius, false, Color, false, true, 15, 15);
	}
	void GSphereGravityWellComp::RenderSceneData()
	{


	}
	math::MVector3 GSphereGravityWellComp::GetGravityAtPosition(math::MVector3 GlobalPosition)
	{
		float SignedDistance = SphereShapeComp->GetSignedDistanceFrom(GlobalPosition);
		if (SignedDistance > 0) return math::MVector3::ZeroVector();
		//debug::Output(debug::EOutputType::Physics, "Physics: GravityWell_%s has sign distance %.3f Pos_(%.3f, %.3f, %.3f)", GetCharName(), (float)SignedDistance, GlobalPosition.X, GlobalPosition.Y, GlobalPosition.Z);
		math::MVector3 GravityDirection = (GetGlobalTransformData().Position - GlobalPosition).GetNormalized();

		if (!math::MVector3::IsValid(GravityDirection))
		{
			debug::Output(debug::EOutputType::Always, "Error GravityDirection for Position_(%.2f, %.2f, %.2f) in GravityWell_%s is invalid", GlobalPosition.X, GlobalPosition.Y, GlobalPosition.Z, this->GetCharName());
			GravityDirection = math::MVector3::ZeroVector();
		}

		return GravityDirection * Strength;
	}
};
