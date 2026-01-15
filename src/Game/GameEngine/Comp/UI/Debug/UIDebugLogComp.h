#ifndef _GUIDEBUGLOGCOMP_h
#define _GUIDEBUGLOGCOMP_h

#include <vector>

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Debug/UIDebugLogTextComp.h"
#include <vendor/miniaudio/miniaudio.h>

namespace ge
{
	class GUIDebugLogComp : public GUIComp
	{
	private:
		std::vector<GUIDebugLogTextComp*> DebugLog;

		int MaxDebugLogLines = 10;

	public:
		GUIDebugLogComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		};

		void Initialize();

		virtual void UpdateTime(float deltaTime);

		virtual void UpdateUI();
		virtual void RenderUI();

	private:
		void CaptureDebugLog();
		void HandleDebugLogLife();

		void DrawDebugLog();
	};
};

#endif //_GUIDEBUGLOGCOMP_h