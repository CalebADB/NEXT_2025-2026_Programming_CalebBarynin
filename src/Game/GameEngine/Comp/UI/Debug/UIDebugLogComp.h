#ifndef _GUIDEBUGLOGCOMP_h
#define _GUIDEBUGLOGCOMP_h

#include <vector>
#include <string>

#include "GameEngine/Comp/UI/UIComp.h"

#include "GameEngine/Comp/UI/Debug/UIDebugLogTextComp.h"
#include <vendor/miniaudio/miniaudio.h>

namespace ge
{
	class GUIDebugLogLine
	{
	public:
		std::string Text = "";
		float RemainingLifeTime = 0.0f;
		bool bIsFrameLife = false;
		bool bShouldDie = false;
	};

	class GUIDebugLogComp : public GUIComp
	{
	private:
		GUIDebugLogTextComp* LogTextComp = nullptr;

		std::vector<GUIDebugLogLine> LogLines;
		int MaxDebugLogLines = 10;

	public:
		GUIDebugLogComp(const std::string& Name)
			:
			GUIComp(Name)
		{
		};

		virtual void Begin();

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