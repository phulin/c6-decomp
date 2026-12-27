#include "GameCore/Lua/ITunerManager.hpp"
#include "GameCore/Tuner/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/ITunerManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9d50
const char * ITunerManager::GetInstanceName() { return "DealManager"; }

// Linux XP2 RVA 0x2d3ec20
void ITunerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRequestUpdate, "RequestUpdate");
}

} // namespace GameCore::Lua
