#ifndef _GTIMECONTAINERPROP_h
#define _GTIMECONTAINERPROP_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Prop/Prop.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

namespace ge
{
	class ATimeContainerProp : public AProp
	{
	private:
		GSphereShapeComp* SphereShapeComp = nullptr;


	public:
		ATimeContainerProp(const std::string& Name)
			:
			AProp(Name)
		{};

		virtual void Begin();
		void Initialize(float Mass, math::MVector3 Velocity, float Radius, math::MVector3 Color);

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	};
};

#endif //_GTIMECONTAINERPROP_h