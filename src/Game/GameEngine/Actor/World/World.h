#ifndef _GWORLD_H
#define _GWORLD_H

#include "GameEngine/Utilities/UtilitiesDebug.h"

namespace ge
{
	class AWorld
	{
	public:
		const std::string Name;

	protected:

	public:
		AWorld(const std::string& Name)
			:
			Name(Name)
		{
		}
		void BeginWorld();

		void UpdateWorld(float deltaTime);
		void RenderWorld();

	};
};

#endif //_GWORLD_H