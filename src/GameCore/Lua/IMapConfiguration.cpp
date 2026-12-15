#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5b50
const GameCore::Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State* L, int) {
    return &ScriptMapBindings::Get(L).map.world.game.config.GetMapConfiguration();
}

// Linux XP2 RVA 0x2cc5b70
void IMapConfiguration::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetValue, "GetValue");
}

// Linux XP2 RVA 0x2cc5b90
int32_t IMapConfiguration::lGetValue(lua_State* L) {
    if (!lua_isstring(L, 1)) return 0;
    return Utility::GetProperty(L, 1, GetInstance(L, 1)->GetValues());
}

// Linux XP2 RVA 0x2cc5b40
const char* IMapConfiguration::GetInstanceName() { return "MapConfiguration"; }

} // namespace GameCore::Lua
