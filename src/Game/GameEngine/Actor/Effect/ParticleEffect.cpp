#include "ParticleEffect.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void AParticleEffect::Update(float deltaTime)
	{
		AActor::Update(deltaTime);
		while (QueuedParticleCount > 0)
		{
			math::MVector3 ParticleVelocity = EmissionDirection * ParticleSpeed;

			float RandRoll = -EmissionDirectionVariance + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (EmissionDirectionVariance + EmissionDirectionVariance)));
			float RandPitch = -EmissionDirectionVariance + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (EmissionDirectionVariance + EmissionDirectionVariance)));
			float RandYaw = -EmissionDirectionVariance + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (EmissionDirectionVariance + EmissionDirectionVariance)));

			float Offset = 0.1f;
			math::MVector3 ParticleOffset = ParticleVelocity.GetNormalized()* Offset;
			ParticleVelocity = ParticleVelocity.GetRotatedBy(math::MQuaternion::FromEuler(math::MVector3(RandRoll, RandPitch, RandYaw)));
			AParticle* Particle = GAMEWORLD->SpawnActor<AParticle>(std::string("Particle"), GAMEWORLD, GetGlobalTransformData().Position + ParticleOffset, GetGlobalTransformData().Rotation);

			Particle->Initialize(ParticleLifetime, ParticleVelocity);

			Particles.push_back(Particle);

			QueuedParticleCount--;
		}
	}

	void AParticleEffect::DriveEffect(float QueuedParticleCount, math::MVector3 EmissionVelocity)
	{
		//this->QueuedParticleCount += QueuedParticleCount / 10.0f;
		this->EmissionDirection = EmissionVelocity;
	}
}
