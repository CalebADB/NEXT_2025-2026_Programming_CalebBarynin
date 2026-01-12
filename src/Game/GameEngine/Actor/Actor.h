#ifndef _AACTOR_H
#define _AACTOR_H

#include <list>

#include "GameEngine/Comp/Scene/SceneComp.h"

namespace ge
{
	class AActor : public GSceneComp
	{
		friend class AWorld;
	private:
		AActor* Owner = nullptr;
		std::list<AActor*> AttachedActors;

	public:
		AActor(const std::string& Name) 
			:
			GSceneComp(Name)
		{}

		virtual void Destroy();

	protected:
		virtual void UpdateGlobalTransform();
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		bool AttachActor(AActor* Actor);
		void DestroyAttachedActors();
		bool DettachActor(AActor* Actor);
		AActor* GetOwner() const;

	protected:
		void CalcGlobalTransformData();
	};
};

#endif //_AACTOR_H