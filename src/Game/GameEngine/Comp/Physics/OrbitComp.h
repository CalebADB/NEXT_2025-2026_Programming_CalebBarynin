#ifndef _GORBITCOMP_H
#define _GORBITCOMP_H

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Comp/Comp.h"

namespace ge
{
	class GOrbitComp : public GComp
	{
	private:
		float Radius = 1.0f;
		float AngularSpeed = 0.0f;
		float AngularPosition = 0.0f;
		math::MVector3 Axis = math::MVector3::UpVector();
		math::MVector3 RadialOrigin = math::MVector3::UpVector();

	public:
		GOrbitComp(const std::string& Name) 
			: 
			GComp(Name) 
		{}
		void Initialize(float Radius, float AngularSpeed, float AngularPosition = 0.0f, math::MVector3 Axis = math::MVector3::UpVector());

	protected:
		virtual void Update(float deltaTime);

	public:
		math::MVector3 GetOrbitRelPosition();
		math::MQuaternion GetOrbitRelRotation();
		
	};
};

#endif //_GCOMP_H