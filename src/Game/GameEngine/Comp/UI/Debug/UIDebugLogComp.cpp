#include "UIDebugLogComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDebugLogComp::Begin()
	{
		GUIComp::Begin();

		LogTextComp = GAMEWORLD->NewComp<GUIDebugLogTextComp>("DebugLogTextComp");
		AttachComp(this, LogTextComp);
	}

	void GUIDebugLogComp::Initialize()
	{
		math::MVector2 DebugPosition = math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - 180.0f);
		GUIComp::Initialize(DebugPosition);

		LogTextComp->Initialize(DebugPosition, MaxDebugLogLines);
	}

	void GUIDebugLogComp::UpdateTime(float deltaTime)
	{
		for (GUIDebugLogLine& LogLine : LogLines)
		{
			if (!LogLine.bIsFrameLife)
			{
				LogLine.RemainingLifeTime -= deltaTime;
			}			
		}
	}

	void GUIDebugLogComp::UpdateUI()
	{
		GUIComp::UpdateUI();

		CaptureDebugLog();
		HandleDebugLogLife();
	}

	void GUIDebugLogComp::RenderUI()
	{
		GUIComp::RenderUI();

		DrawDebugLog();
	}

	void GUIDebugLogComp::CaptureDebugLog()
	{
		for (std::string LogText : debug::OutputLog.Log)
		{			
			GUIDebugLogLine LogLine = GUIDebugLogLine();

			LogLine.Text = LogText;
			LogLine.RemainingLifeTime = 15.0f;

			LogLines.push_back(LogLine);
		}

		for (std::string LogText : debug::OutputLogFrameLife.Log)
		{
			GUIDebugLogLine LogLine = GUIDebugLogLine();

			LogLine.Text = LogText;
			LogLine.bIsFrameLife = true;

			LogLines.push_back(LogLine);
		}

		debug::OutputLog.Log.clear();
		debug::OutputLogFrameLife.Log.clear();
	}

	void GUIDebugLogComp::HandleDebugLogLife()
	{
		for (GUIDebugLogLine& LogLine : LogLines)
		{
			if (!LogLine.bIsFrameLife
				&&
				LogLine.RemainingLifeTime <= 0.0f)
			{
				LogLine.bShouldDie = true;
			}
		}

		for (auto it = LogLines.begin(); it != LogLines.end(); )
		{
			if ((*it).bShouldDie)
			{
				it = LogLines.erase(it);
			}
			else
			{
				++it;
			}
		}
	}

	void GUIDebugLogComp::DrawDebugLog()
	{
		std::vector<std::vector<std::string>> ParamStrings;
		for (int Idx = 0; Idx < LogLines.size(); Idx++)
		{
			if (Idx < MaxDebugLogLines)
			{
				ParamStrings.push_back({ LogLines[Idx].Text });
			}

			if (LogLines[Idx].bIsFrameLife)
			{
				LogLines[Idx].bShouldDie = true;
			}
		}

		LogTextComp->SetParamText(ParamStrings);

		LogTextComp->RenderUI();
	}
}
