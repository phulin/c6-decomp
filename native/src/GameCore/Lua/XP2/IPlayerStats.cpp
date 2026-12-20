#include "GameCore/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebb10
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerStats>();
}

// Linux XP2 RVA 0x2cebb80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerStats::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeScienceVictoryPoints, 0, "lChangeScienceVictoryPoints", 0);
    lua_setfield(L, t, "ChangeScienceVictoryPoints");
}

} // namespace GameCore::Lua::XP2
