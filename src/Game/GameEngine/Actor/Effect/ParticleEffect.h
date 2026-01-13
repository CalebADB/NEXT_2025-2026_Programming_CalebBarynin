#ifndef _APARTICLEEFFECT_H
#define _APARTICLEEFFECT_H

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Actor/Effect/Particle.h"

namespace ge
{
	class AParticleEffect : public AActor
	{
	private:
		std::vector<AParticle*> Particles;
		float ParticleLifetime = 1.0;
		float ParticleSpeed = 1;
		float ParticleSpawnRadius = 1;
		float EmissionDirectionVariance = 0.1;

		float QueuedParticleCount = 0;
		math::MVector3 EmissionDirection = math::MVector3::ZeroVector();

	public:
		AParticleEffect(const std::string& Name)
			:
			AActor(Name)
		{};

	protected:
		virtual void Update(float deltaTime);

	public:
		void DriveEffect(float QueuedParticleCount, math::MVector3 EmissionVelocity);
	};
};

#endif //_APARTICLEEFFECT_H