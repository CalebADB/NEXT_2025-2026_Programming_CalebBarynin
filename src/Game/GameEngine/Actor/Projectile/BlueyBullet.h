#ifndef _ABLUEYBULLET_H
#define _ABLUEYBULLET_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Projectile/Bullet.h"

#include "GameEngine/Comp/Scene/Mesh/CubeMeshComp.h"

namespace ge
{
	class ABlueyBullet : public ABullet
	{
	private:
		GCubeMeshComp * CubeMeshComp = nullptr;

		math::MVector3 Color = math::MVector3::GetColorRGB(120, 120, 240);
		float Mass = 0.3f;
		float Size = 1.3f;

	public:
		ABlueyBullet(const std::string& Name)
			:
			ABullet(Name)
		{
		};

		virtual void Begin();

		void Initialize(math::MVector3 Velocity);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:


	private:


	};
};

#endif //_ABLUEYBULLET_H