#include "GameCore/Lua/IGameCapabilities.hpp"
#include "uint.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Game/Capabilities/Functions.hpp"
#include "au/GameCore/Lua/IGameCapabilities.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9ad0
const char * IGameCapabilities::GetInstanceName() { return "GameCapabilities"; }

// Linux XP2 RVA 0x2d3e7f0
void IGameCapabilities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lHasCapability, "HasCapability");
}

// Linux XP2 RVA 0x2d3e7e0
Game::Capabilities::Manager* IGameCapabilities::GetInstance(lua_State*, int) {
    return const_cast<Game::Capabilities::Manager*>(&Game::Capabilities::Get());
}

// Linux XP2 RVA 0x2d3e810
int32 IGameCapabilities::lHasCapability(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        if (lua_isnumber(L, 1)) {
            const uint hash = lua_tointeger(L, 1);
            result = GetInstance(L, 1)->HasCapability(hash);
        } else if (lua_isstring(L, 1)) {
            const char* name = lua_tostring(L, 1);
            if (*name) result = GetInstance(L, 1)->HasCapability(name);
        }
    }
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Lua
