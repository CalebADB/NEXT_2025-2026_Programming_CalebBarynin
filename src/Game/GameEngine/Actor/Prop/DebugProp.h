#ifndef _GDEBUGPROP_h
#define _GDEBUGPROP_h

#include "GameEngine/Utilities/UtilitiesMath.h"

#include "GameEngine/Actor/Prop/Prop.h"

#include "GameEngine/Comp/Scene/Shape/ShapeComp.h"

#include "GameEngine/Actor/Prop/TimeContainerProp.h"

namespace ge
{
	class ADebugProp : public AProp
	{
	private:
		GSphereShapeComp* BodyComp = nullptr;
		GSphereShapeComp* HeadComp = nullptr;
		GSphereShapeComp* ArmComp = nullptr;

		ATimeContainerProp* RelatedProp = nullptr;

		float RotationSpeed = 10.0f;
	public:
		ADebugProp(const std::string& Name)
			:
			AProp(Name)
		{};

		virtual void Begin();
		void Initialize();

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();
	};
};

#endif //_GDEBUGPROP_h