#ifndef _UTILITIESDEBUG_H
#define _UTILITIESDEBUG_H

// THIS CODE IS PURELY FOR DEBUGGING TO VISUAL STUDIO OUTPUT PANE. THERE IS NO WAY TO AVOID USING AN API TO UTILIZE A LOG. 
//#include <windows.h> 

#include "../ContestAPI/app.h"

#include <vector>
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
            ToScreen,
            ToScreenFrameLife,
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
        public:
            std::vector<std::string> Log = std::vector<std::string>();
        };
       

        inline FOutputLog OutputLog;
        inline FOutputLog OutputLogFrameLife;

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
            //OutputDebugStringW(WideString.c_str());

            if (Type == EOutputType::ToScreen)
            {
                OutputLog.Log.push_back(Buffer);
            }
            if (Type == EOutputType::ToScreenFrameLife)
            {
                OutputLogFrameLife.Log.push_back(Buffer);
            }
        }
    }
};

#endif //_UTILITIESDEBUG_H
