#include "PhysicalComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GPhysicalComp::Begin()
	{
		GComp::Begin();
	}

	void GPhysicalComp::Initialize(float Mass, math::MVector3 Velocity)
	{
		this->Mass = Mass;
		this->Velocity = Velocity;

		GAMEWORLD->PhysicsManagerComp->AddPhysicalComp(this);
	}
	
	bool GPhysicalComp::CalcCollision(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2)
	{
		if (!PhysicalComp1 || !PhysicalComp2)
			return false; // Invalid pointers

		// Iterate through all shapes in the first physical component
		for (GShapeComp* Shape1 : PhysicalComp1->Shapes)
		{
			// Get global position of the current shape in PhysicalComp1
			math::MVector3 Pos1 = Shape1->GetGlobalTransformData().Position;

			// Iterate through all shapes in the second physical component
			for (GShapeComp* Shape2 : PhysicalComp2->Shapes)
			{
				// Get global position of the current shape in PhysicalComp2
				math::MVector3 Pos2 = Shape2->GetGlobalTransformData().Position;

				// Check the distance between Shape1 and Shape2
				float Distance = (Pos2 - Pos1).GetMagnitude();

				// Use the signed distance function to check for intersection
				float DistanceToShape1 = Shape2->GetSignedDistanceFrom(Pos1);
				float DistanceToShape2 = Shape1->GetSignedDistanceFrom(Pos2);

				// If the distance between centers is less than the sum of the distances to their surfaces, there is a collision
				if (Distance > (DistanceToShape1 + DistanceToShape2))
					return true; // Collision detected
			}
		}

		return false; // No collision detected
	}

	math::MVector3 GPhysicalComp::CalcImpulse(GPhysicalComp* PhysicalComp1, GPhysicalComp* PhysicalComp2)
	{
		if (!PhysicalComp1 || !PhysicalComp2)
		{
			return math::MVector3::ZeroVector(); // Early exit on invalid input
		}
		// Calculate the collision normal
		math::MVector3 collisionNormal = (PhysicalComp1->GetActorRoot()->GetGlobalTransformData().Position - PhysicalComp2->GetActorRoot()->GetGlobalTransformData().Position).GetNormalized();
		if (!math::MVector3::IsValid(collisionNormal))
		{
			debug::Output(debug::EOutputType::Always, "Collision between PhysicalComp1_%s and PhysicalComp2_%s, created an invalid collision normal", PhysicalComp1->GetCharName(), PhysicalComp2->GetCharName());
			collisionNormal = math::MVector3::ZeroVector();
		}

		// Calculate relative velocity
		math::MVector3 relativeVelocity = PhysicalComp1->Velocity - PhysicalComp2->Velocity;

		// Calculate the velocity component along the normal
		float velocityAlongNormal = math::MVector3::CalcDotProduct(relativeVelocity, collisionNormal);

		if (velocityAlongNormal > 0)
			return math::MVector3::ZeroVector(); // Bodies are moving away from each other

		// Calculate reduced mass
		float reducedMass = (PhysicalComp1->Mass * PhysicalComp2->Mass) / (PhysicalComp1->Mass + PhysicalComp2->Mass);

		// Coefficient of restitution
		float elasticity = 1.0; // Perfectly elastic collision

		// Calculate impulse scalar
		float impulseMagnitude = (1 + elasticity) * velocityAlongNormal / (1 / PhysicalComp1->Mass + 1 / PhysicalComp2->Mass);

		// Return impulse vector
		return collisionNormal * impulseMagnitude;
	}

	void GPhysicalComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		Velocity = Velocity + (FrameAcceleration * deltaTime);

		for (math::MVector3 Impulse : Impulses)
		{
			Velocity = Velocity + (Impulse / Mass);
			if (this->GetName() == "PlayerPhysicalComp")
			{
				debug::Output(debug::EOutputType::Physics, "%20s 5 Velocity: (%.2f, %.2f, %.2f), Impulse: (%.2f, %.2f, %.2f), %.2f", this->GetCharName(), Velocity.X, Velocity.Y, Velocity.Z, Impulse.X, Impulse.Y, Impulse.Z, Mass);
			}
		}

		if (Velocity.GetMagnitude() > MAX_SPEED)
		{
			Velocity = (Velocity / Velocity.GetMagnitude()) * MAX_SPEED;
		}

		FrameAcceleration = math::MVector3::ZeroVector();
		Impulses.clear();
	}

	void GPhysicalComp::Destroy()
	{
		GAMEWORLD->PhysicsManagerComp->RemovePhysicalComp(this);

		GComp::Destroy();
	}

	void GPhysicalComp::SetPhysicsType(const EPhysicsType PhysicsType)
	{
		this->PhysicsType = PhysicsType;
		switch(PhysicsType)
		{
		case EPhysicsType::Space:
		{
			break;
		}
		case EPhysicsType::PlanetSurface:
		{
			Impulses.clear();
			Velocity = math::MVector3::ZeroVector();
			FrameAcceleration = math::MVector3::ZeroVector();
			break;
		}
		} 
	}

	void GPhysicalComp::AddShape(GShapeComp* Shape)
	{	
		Shapes.push_back(Shape);

		MaxCollisionBound = Shape->GetMaxSize() * 2 > MaxCollisionBound ? Shape->GetMaxSize() * 2 : MaxCollisionBound;
	}

	void GPhysicalComp::AddAcceleration(math::MVector3 Acceleration)
	{
		switch (PhysicsType)
		{
		case EPhysicsType::Space:
		{
			FrameAcceleration = FrameAcceleration + Acceleration;
			break;
		}
		}

	}

	math::MVector3 GPhysicalComp::GetLinearDisplacement(float deltaTime)
	{
		return Velocity * deltaTime;
	}

	void GPhysicalComp::AddLinearImpulse(GPhysicalComp* InstigatingPhysicalComp, math::MVector3 Impulse)
	{
		if (CheckOngoingCollision(InstigatingPhysicalComp))
		{
			debug::Output(debug::Physics, "Warning: %s Recollided with %s", this->GetCharName(), this->GetCharName());
			return;
		}		
		
		if (!math::MVector3::IsValid(Impulse))
		{
			return;
		}

		if (InstigatingPhysicalComp != nullptr) OngoingCollidingPhysicalComps.push_back(InstigatingPhysicalComp);
		Impulses.push_back(Impulse);
	}

	void GPhysicalComp::AddOngoingCollisionBufferFrames(GPhysicalComp* InstigatingPhysicalComp, int BufferFrames)
	{
		if (InstigatingPhysicalComp != nullptr)
		{
			if (!CheckOngoingCollisionBufferFrames(InstigatingPhysicalComp))
			{
				OngoingCollidingPhysicalCompBufferFrames.insert(std::make_pair(InstigatingPhysicalComp, BufferFrames));
			}
			else
			{
				OngoingCollidingPhysicalCompBufferFrames[InstigatingPhysicalComp] += BufferFrames;
			}
		}
		else
		{
			debug::Output(debug::EOutputType::Physics, "AddOngoingCollisionBufferFrames_%s, was given InstigatingPhysicalComp null reference", GetCharName());
		}
	}

	bool GPhysicalComp::CheckOngoingCollision(GPhysicalComp* InstigatingPhysicalComp)
	{
		if (OngoingCollidingPhysicalComps.size() > 0)
		{
			debug::Output(debug::EOutputType::Physics, "OngoingCollidingPhysicalComps");
		}
		return std::find(OngoingCollidingPhysicalComps.begin(), OngoingCollidingPhysicalComps.end(), InstigatingPhysicalComp) != OngoingCollidingPhysicalComps.end();
	}

	bool GPhysicalComp::CheckOngoingCollisionBufferFrames(GPhysicalComp* InstigatingPhysicalComp)
	{
		return OngoingCollidingPhysicalCompBufferFrames.find(InstigatingPhysicalComp) != OngoingCollidingPhysicalCompBufferFrames.end();
	}

	void GPhysicalComp::HandleOngoingCollisions()
	{
		// Iterator for the vector
		auto it = OngoingCollidingPhysicalComps.begin();

		// Iterate through the vector
		while (it != OngoingCollidingPhysicalComps.end())
		{
			// Check for collision with each other component in the vector
			bool collisionExists = false;
			for (auto& otherComp : OngoingCollidingPhysicalComps)
			{
				if (*it != otherComp && CalcCollision(*it, otherComp))
				{
					collisionExists = true;
					break; // Stop checking further if a collision is found
				}
			}

			if (CheckOngoingCollisionBufferFrames(*it))
			{
				if (OngoingCollidingPhysicalCompBufferFrames[*it] > 1)
				{
					OngoingCollidingPhysicalCompBufferFrames[*it]--;
				}
				else
				{
					OngoingCollidingPhysicalCompBufferFrames.erase(*it);
				}
			}
			// If no collision exists, remove the component from the vector
			else if (!collisionExists)
			{

				// Using erase on a vector invalidates the current iterator
				// Erase returns the next valid iterator
				it = OngoingCollidingPhysicalComps.erase(it);
			}
			else
			{
				// Increment the iterator if the element was not erased
				++it;
			}
		}
	}

	void GPhysicalComp::StopMovement()
	{
		Velocity = math::MVector3::ZeroVector();
	}

	void GPlanetPhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::Planet;
	}
	void GPlanetPhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);
	}

	void GPlayerPhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::Player;
	}
	void GPlayerPhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);

		debug::Output(debug::EOutputType::Physics, "%20s 0 PlayerPosition: (%.2f, %.2f, %.2f)", this->GetCharName(), GetGlobalTransformData().Position.X, GetGlobalTransformData().Position.Y, GetGlobalTransformData().Position.Z);
	}

	void GPressureWavePhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::PressureWave;
	}
	void GPressureWavePhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);
	}

	void GProjectilePhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::Projectile;
	}
	void GProjectilePhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);
	}

	void GPropPhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::Prop;
	}
	void GPropPhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);
	}

	void GTriggerPhysicalComp::Begin()
	{
		GPhysicalComp::Begin();

		PhysicalType = EPhysicalType::Trigger;
	}

	void GTriggerPhysicalComp::Update(float deltaTime)
	{
		GPhysicalComp::Update(deltaTime);
	}

};
