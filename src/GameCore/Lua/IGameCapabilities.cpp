#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IGameCapabilities.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3e7e0
GameCore::Game::Capabilities::Manager* IGameCapabilities::GetInstance(lua_State* L, int) {
    auto* manager = ScriptMapBindings::Get(L).map.world.game.capability_manager;
    return manager ? manager : &GameCore::Game::Capabilities::Manager::Edit(nullptr);
}

// Linux XP2 RVA 0x2d3e7f0
void IGameCapabilities::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lHasCapability, "HasCapability");
}

// Linux XP2 RVA 0x2d3e810
int32_t IGameCapabilities::lHasCapability(lua_State* L) {
    bool present = false;
    if (lua_gettop(L) > 0) {
        if (lua_isnumber(L, 1)) {
            const auto hash = static_cast<unsigned>(lua_tointeger(L, 1));
            present = GetInstance(L, 1)->HasCapability(hash);
        } else if (lua_isstring(L, 1)) {
            const char* name = lua_tolstring(L, 1, nullptr);
            if (*name) present = GetInstance(L, 1)->HasCapability(name);
        }
    }
    lua_pushboolean(L, present);
    return 1;
}

// Linux XP2 RVA 0x2ce9ad0
const char* IGameCapabilities::GetInstanceName() { return "GameCapabilities"; }

} // namespace GameCore::Lua
