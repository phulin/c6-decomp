#include "GameCore/Cache/Lua/XP1/IMap.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e9e0
void IMap::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IMap::RegisterMembers(L);
    RegisterMethod(L, lGetContinentPlotsLoyalty, "GetContinentPlotsLoyalty");
}

} // namespace GameCore::Cache::Lua::XP1
