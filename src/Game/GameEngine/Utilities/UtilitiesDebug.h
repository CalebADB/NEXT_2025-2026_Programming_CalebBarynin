#ifndef _UTILITIESDEBUG_H
#define _UTILITIESDEBUG_H

// THIS CODE IS PURELY FOR DEBUGGING TO VISUAL STUDIO OUTPUT PANE. THERE IS NO WAY TO AVOID USING AN API TO UTILIZE A LOG. 
//#include <windows.h> 

#include "../ContestAPI/app.h"

#include <string>
#include <map>

namespace ge
{
    namespace debug
    {
        enum EOutputType
        {
            Initialize,
            Update,
            Physics,
            Render,
            Always // Used primarily for ERROR calls
        };
        static bool PRINTDEBUGINITIALIZE = false;
        static bool PRINTDEBUGUPDATE = false;
        static bool PRINTDEBUGPHYSICS = false;
        static bool PRINTDEBUGRENDER = false;
        static bool PRINTDEBUGALWAYS = true;

        static bool PRINTOUTPUTLOG = false;

        class FOutputLog
        {
        private:
            std::map<int, float> OutputLogMessageTime;
            std::map<int, char[]> OutputLogMessageString;
            float OldestMessageIdx = 0;
            float NextMessageIdx = 0;
            float MaxOutputLogMessages = 10;

            void UpdateLog(float deltaTime)
            {
                int MessageIdx = OldestMessageIdx;

                while (MessageIdx < NextMessageIdx)
                {
                    auto it = OutputLogMessageTime.find(MessageIdx);

                    if (it != OutputLogMessageTime.end())
                    {
                        float NewOutputLogMessageTime = OutputLogMessageTime[MessageIdx] - deltaTime;
                        if (NewOutputLogMessageTime < 0)
                        {
                            OutputLogMessageTime.erase(MessageIdx);
                            OutputLogMessageString.erase(MessageIdx);

                            if (OldestMessageIdx == MessageIdx)
                            {
                                OldestMessageIdx++;
                            }
                        }
                    }

                    MessageIdx++;
                }
            }

            void RenderLog()
            {
                if (!PRINTOUTPUTLOG) return;
                int OutputLogIdx = 1;
                for (const auto& [_, MessageString] : OutputLogMessageString)
                {
                    if (OutputLogIdx > MaxOutputLogMessages)
                    {
                        break;
                    }
                    App::Print(10, 10, MessageString, 1.0f, 1.0f, 1.0f, GLUT_BITMAP_TIMES_ROMAN_10);

                    OutputLogIdx++;
                }
            }
        };

        template<typename... Args>
        void Output(EOutputType Type, const char* inString, Args... args)
        {
            switch (Type)
            {
            case Initialize:
                if (!PRINTDEBUGINITIALIZE) return;
                break;
            case Update:
                if (!PRINTDEBUGUPDATE) return;
                break;
            case Physics:
                if (!PRINTDEBUGPHYSICS) return;
                break;
            case Render:
                if (!PRINTDEBUGRENDER) return;
                break;
            case Always:
                if (!PRINTDEBUGALWAYS) return;
                break;
            }

            char buffer[100];
            int x = 10;
            snprintf(buffer, sizeof(buffer), inString, args...);

            // Convert to std::wstring
            std::wstring wideString;
            for (size_t i = 0; i < std::strlen(buffer); ++i) {
                wideString += static_cast<wchar_t>(buffer[i]);
            }

            wideString += static_cast<wchar_t>('\n');

            // Use OutputDebugStringW for wide strings
            OutputDebugStringW(wideString.c_str());
            App::Print(10, 10, buffer, 1.0f, 1.0f, 1.0f, GLUT_BITMAP_TIMES_ROMAN_10);
        }
    }
};

#endif //_UTILITIESDEBUG_H
