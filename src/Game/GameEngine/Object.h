#ifndef _GOBJECT_H
#define _GOBJECT_H

#include <string>

#include "GameEngine/Utilities/UtilitiesDebug.h"

namespace ge
{
	class GObject
	{
	private:
		const std::string Name;

		bool bIsAlive = true;
		bool bIsBegun = false;
		bool bIsEnabled = false;

	public:
		GObject()
			:
			Name(std::string("NullName"))
		{
			debug::Output(debug::EOutputType::Always, "Error: GObject default contstructor called");
		}
		GObject(const std::string& Name)
			:
			Name(Name)
		{
		}

		virtual void Begin();
		virtual void Destroy();

		virtual ~GObject() = default;

	protected:
		virtual void SetIsEnabled(bool bInIsEnabled);

	public:

		std::string GetName() const;
		const char* GetCharName() const;
		bool GetIsEnabled() const;
		bool GetIsAlive() const;

	};
};

#endif //_GOBJECT_H