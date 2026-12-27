#include "GameCore/Lua/IAutoplayManager.hpp"
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IAutoplayManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0510
void IAutoplayManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetTurns, "SetTurns");
    RegisterMethod(L, lGetTurns, "GetTurns");
    RegisterMethod(L, lSetReturnAsPlayer, "SetReturnAsPlayer");
    RegisterMethod(L, lGetReturnAsPlayer, "GetReturnAsPlayer");
    RegisterMethod(L, lSetObserveAsPlayer, "SetObserveAsPlayer");
    RegisterMethod(L, lGetObserveAsPlayer, "GetObserveAsPlayer");
    RegisterMethod(L, lSetDisableAssertsForAutoplay, "SetDisableAssertsForAutoplay");
    RegisterMethod(L, lGetDisableAssertsForAutoplay, "GetDisableAssertsForAutoplay");
    RegisterMethod(L, lSetActive, "SetActive");
    RegisterMethod(L, lIsActive, "IsActive");
}

// Linux XP2 RVA 0x2ce99d0
const char * IAutoplayManager::GetInstanceName() { return "AutoplayManager"; }

} // namespace GameCore::Lua
