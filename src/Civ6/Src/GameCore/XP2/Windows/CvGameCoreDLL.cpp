#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Platform/Common/Platform_IDebugHelper.h"
#include "CivTech/Libs/Platform/Windows/Platform_System.h"

extern "C" GameCore::Interfaces::IContext1* DllCreateGameContext() {
    return GameCore::Exports::Context::Create();
}

extern "C" void DllDestroyGameContext(GameCore::Interfaces::IContext1* context) {
    GameCore::Exports::Context::Destroy(static_cast<GameCore::Exports::Context*>(context));
}

BOOL DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID) {
    if (ul_reason_for_call != 0) {
        if (ul_reason_for_call == 1) {
            auto* helper = Platform::GetDebugHelper();
            if (helper) Platform::GetDebugHelper()->LoadSymbols(hModule);
        }
        return 1;
    }
    GameCore::Exports::Context::DestroyAll();
    return 1;
}
