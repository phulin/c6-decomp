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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0710
int32 IAutoplayManager::lGetDisableAssertsForAutoplay(lua_State * L) {
    lua_pushboolean(L, GameCore::Game::Autoplay::Manager::GetDisableAssertsForAutoplay());
    return 1;
}

// Linux XP2 RVA 0x2ca0610
int32 IAutoplayManager::lGetTurns(lua_State * L) {
    lua_pushinteger(L, GameCore::Game::Autoplay::Manager::GetTurns());
    return 1;
}

// Linux XP2 RVA 0x2ca0750
int32 IAutoplayManager::lIsActive(lua_State * L) {
    lua_pushboolean(L, GameCore::Game::Autoplay::Manager::IsActive());
    return 1;
}

// Linux XP2 RVA 0x2ca0730
int32 IAutoplayManager::lSetActive(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetActive(lua_toboolean(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2ca06f0
int32 IAutoplayManager::lSetDisableAssertsForAutoplay(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetDisableAssertsForAutoplay(lua_toboolean(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2ca05f0
int32 IAutoplayManager::lSetTurns(lua_State * L) {
    GameCore::Game::Autoplay::Manager::SetTurns(lua_tointeger(L, 1));
    return 0;
}

} // namespace GameCore::Lua
