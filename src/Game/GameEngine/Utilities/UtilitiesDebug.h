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
        static bool PRINT_DEBUG_INITIALIZE = false;
        static bool PRINT_DEBUG_UPDATE = false;
        static bool PRINT_DEBUG_PHYSICS = false;
        static bool PRINT_DEBUG_RENDER = false;
        static bool PRINT_DEBUG_ALWAYS = true;

        static bool PRINT_OUTPUT_LOG = false;

        class FOutputLog
        {
        private:
            std::map<int, float> OutputLogMessageTime;
            std::map<int, std::string> OutputLogMessageString;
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
                //if (!PRINT_OUTPUT_LOG) return;
                //int OutputLogIdx = 1;
                //for (const auto& [_, MessageString] : OutputLogMessageString)
                //{
                //    if (OutputLogIdx > MaxOutputLogMessages)
                //    {
                //        break;
                //    }
                //    App::Print(10, 10, MessageString, 1.0f, 1.0f, 1.0f, GLUT_BITMAP_TIMES_ROMAN_10);

                //    OutputLogIdx++;
                //}
            }
        };

        template<typename... Args>
        void Output(EOutputType Type, const char* InString, Args... args)
        {
            switch (Type)
            {
            case Initialize:
                if (!PRINT_DEBUG_INITIALIZE) return;
                break;
            case Update:
                if (!PRINT_DEBUG_UPDATE) return;
                break;
            case Physics:
                if (!PRINT_DEBUG_PHYSICS) return;
                break;
            case Render:
                if (!PRINT_DEBUG_RENDER) return;
                break;
            case Always:
                if (!PRINT_DEBUG_ALWAYS) return;
                break;
            }

            char Buffer[100];
            snprintf(Buffer, sizeof(Buffer), InString, args...);

            // Convert to std::wstring
            std::wstring WideString;
            for (size_t i = 0; i < std::strlen(Buffer); ++i) {
                WideString += static_cast<wchar_t>(Buffer[i]);
            }

            WideString += static_cast<wchar_t>('\n');

            // Use OutputDebugStringW for wide strings
            OutputDebugStringW(WideString.c_str());
            //App::Print(10, 10, Buffer, 1.0f, 1.0f, 1.0f, GLUT_BITMAP_TIMES_ROMAN_10);
        }
    }
};

#endif //_UTILITIESDEBUG_H
