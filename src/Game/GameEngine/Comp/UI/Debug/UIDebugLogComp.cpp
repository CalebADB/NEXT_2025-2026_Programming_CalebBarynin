#include "UIDebugLogComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDebugLogComp::Initialize()
	{
		GUIComp::Initialize(Position);
	}

	void GUIDebugLogComp::UpdateTime(float deltaTime)
	{
		for (GUIDebugLogTextComp* LogTextComp : DebugLog)
		{
			LogTextComp->UpdateTime(deltaTime);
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
			GUIDebugLogTextComp* LogTextComp = GAMEWORLD->NewComp<GUIDebugLogTextComp>("DebugLogTextComp");
			AttachComp(this, LogTextComp);

			DebugLog.push_back(LogTextComp);

			LogTextComp->Initialize(LogText, 5.0f);
		}

		debug::OutputLog.Log.clear();
	}

	void GUIDebugLogComp::HandleDebugLogLife()
	{
		for (auto it = DebugLog.begin(); it != DebugLog.end(); )
		{
			if ((*it)->GetRemainingLifeTime() < 0.0f)
			{
				it = DebugLog.erase(it);
			}
			else
			{
				++it;
			}
		}
	}

	void GUIDebugLogComp::DrawDebugLog()
	{
		int DebugLogLines = (((MaxDebugLogLines) < (DebugLog.size())) ? (MaxDebugLogLines) : (DebugLog.size()));
		for (int Idx = 0; Idx < DebugLogLines; Idx++)
		{
			DebugLog[Idx]->SetPosition(math::MVector2(200, 200 + (Idx * 30)));
			DebugLog[Idx]->RenderUI();
		}
	}
}
