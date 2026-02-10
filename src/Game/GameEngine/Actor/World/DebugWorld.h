#ifndef _GDEBUGWORLD_H
#define _GDEBUGWORLD_H

#include <string>
#include <vector>
#include <memory>
#include <type_traits>

#include "GameEngine/Utilities/UtilitiesDebug.h"

//#include "GameEngine/Actor/Actor.h"

#include "GameEngine/Comp/Manager/Game/GameManager.h"
#include "GameEngine/Comp/Manager/UI/UIManager.h"
#include "GameEngine/Comp/Manager/Render/RenderManager.h"
#include "GameEngine/Comp/Manager/Physics/PhysicsManager.h"

#include "GameEngine/Comp/Scene/Mesh/SphereMeshComp.h"
#include "GameEngine/Object.h"

namespace ge
{
	class ADebugWorld : public AActor
	{
	public:

	protected:
		int frame = 0;

		std::vector<std::unique_ptr<GObject>> Objects;

		GObject* DebugObject = nullptr;

	private:
		bool bShouldCreateObjects = false;
		bool bShouldCreateObjectsPressed = false;

		bool bShouldDeleteObjects = false;
		bool bShouldDeleteObjectsPressed = false;

	public:
		ADebugWorld(const std::string& Name)
			:
			AActor(Name)
		{
		}

		void BeginWorld();

		void UpdateWorld(float deltaTime);
		void RenderWorld();

	public:
		//template <typename AActorSubclass>
		//AActorSubclass* SpawnActor(const std::string& Name, AActor* Owner, math::MVector3 LocalPosition, math::MQuaternion LocalRotation)
		//{
		//	static_assert(std::is_base_of<AActor, AActorSubclass>::value, "AActorSubclass must be a derived class of AActor");
		//	std::unique_ptr<AActorSubclass> ActorInstance = std::make_unique<AActorSubclass>(Name);

		//	if (!ActorInstance)
		//	{
		//		debug::Output(debug::EOutputType::Always, "Error: SpawnActor created a nullptr");

		//		return nullptr;
		//	}

		//	AActorSubclass* Actor = ActorInstance.get();

		//	Objects.push_back(std::move(ActorInstance));

		//	Owner->AttachActor(Actor);

		//	Actor->SetLocalTransformData(math::MTransformData(LocalPosition, LocalRotation, math::MVector3::OneVector()));
		//	Actor->Begin();

		//	return Actor;
		//}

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
		void CreateObjects();
		void DeleteObjects();

	};
};

#endif //_GDEBUGWORLD_H