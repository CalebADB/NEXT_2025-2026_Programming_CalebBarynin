#ifndef _AACTOR_H
#define _AACTOR_H

#include <vector>

#include "GameEngine/Comp/Scene/SceneComp.h"

namespace ge
{
	class AActor : public GSceneComp
	{
		friend class AWorld;

	private:
		AActor* Owner = nullptr;
		std::vector<AActor*> AttachedActors;

		bool bIsPhysicalCompInPhysicsManager = false;

	public:
		AActor(const std::string& Name) 
			:
			GSceneComp(Name)
		{}

		virtual void Destroy();

	protected:
		virtual void Update(float deltaTime);
		virtual void Render();

	public:
		virtual void UpdateGlobalTransform();
		bool AttachActor(AActor* Actor);
		void DestroyAttachedActors();
		bool DettachActor(AActor* Actor);
		AActor* GetOwner() const;
		const std::vector<AActor*>& GetAttachedActors() const;

		bool GetPhysicalCompInPhysicsManager();
		void SetPhysicalCompInPhysicsManager(bool bIsPhysicalCompInPhysicsManager);

	protected:
		void CalcGlobalTransformData();
	};
};

#endif //_AACTOR_H