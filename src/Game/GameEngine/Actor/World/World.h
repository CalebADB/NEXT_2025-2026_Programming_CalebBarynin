#ifndef _GWORLD_H
#define _GWORLD_H

#include <string>
#include <vector>
#include <memory>
#include <type_traits>

#include "GameEngine/Utilities/UtilitiesDebug.h"

#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Manager/Game/GameManager.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"

namespace ge
{
	class AWorld : public AActor
	{
	public:
		// World Managers
		GGameManagerComp* GameManagerComp = nullptr;

		GUIManagerComp* UIManagerComp = nullptr;

		GRenderManagerComp* RenderManagerComp = nullptr;

		GPhysicsManagerComp* PhysicsManagerComp = nullptr;
		bool bIsPhysicsPausedPressed = false;
		bool bIsPhysicsPaused = false;

	protected:
		int frame = 0;

		std::vector<std::unique_ptr<GObject>> Objects;

	private:
		GObject* DebugObject = nullptr;

		bool bShouldCreateObjects = false;
		bool bShouldCreateObjectsPressed = false;

		bool bShouldDeleteObjects = false;
		bool bShouldDeleteObjectsPressed = false;

	public:
		AWorld(const std::string& Name)
			:
			AActor(Name)
		{
		}

		void BeginWorld();

		void UpdateWorld(float deltaTime);
		void RenderWorld();

		void RemoveActorFromWorld(AActor* Actor);

		void ClearWorld();

	public:
		template <typename AActorSubclass>
		AActorSubclass* SpawnActor(const std::string& Name, AActor* Owner, math::MVector3 LocalPosition, math::MQuaternion LocalRotation)
		{
			static_assert(std::is_base_of<AActor, AActorSubclass>::value, "AActorSubclass must be a derived class of AActor");
			std::unique_ptr<AActorSubclass> ActorInstance = std::make_unique<AActorSubclass>(Name);

			if (!ActorInstance)
			{
				debug::Output(debug::EOutputType::Always, "Error: SpawnActor created a nullptr");

				return nullptr;
			}

			AActorSubclass* Actor = ActorInstance.get();

			Objects.push_back(std::move(ActorInstance));

			Owner->AttachActor(Actor);

			Actor->SetLocalTransformData(math::MTransformData(LocalPosition, LocalRotation, math::MVector3::OneVector()));
			Actor->Begin();

			return Actor;
		}

		template <typename GCompSubclass>
		GCompSubclass* NewComp(const std::string& Name)
		{
			static_assert(std::is_base_of<GComp, GCompSubclass>::value, "GCompSubclass must be a derived class of GComp");

			std::unique_ptr<GCompSubclass> CompInstance = std::make_unique<GCompSubclass>(Name);

			if (!CompInstance)
			{
				debug::Output(debug::EOutputType::Always, "Error: NewComp created a nullptr");

				return nullptr;
			}

			GCompSubclass* Comp = CompInstance.get();

			Objects.push_back(std::move(CompInstance));

			Comp->Begin();

			return Comp;
		}

		template <typename GObjectSubclass>
		GObjectSubclass* NewObject(const std::string& Name)
		{
			static_assert(std::is_base_of<GObject, GObjectSubclass>::value, "GObjectSubclass must be a derived class of GObject");

			std::unique_ptr<GObjectSubclass> ObjectInstance = std::make_unique<GObjectSubclass>(Name);

			if (!ObjectInstance)
			{
				debug::Output(debug::EOutputType::Always, "Error: NewObject created a nullptr");

				return nullptr;
			}

			GObjectSubclass* Object = ObjectInstance.get();

			Objects.push_back(std::move(ObjectInstance));

			Object->Begin();

			return Object;
		}

		void HandleGarbage();


	private:
		void CreateDebugObjects();
		void DeleteDebugObjects();
	};
};

#endif //_GWORLD_H