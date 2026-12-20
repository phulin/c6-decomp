#include "GameCore/Cache/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813890
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2813900
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayerDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromAlliances, 0, "lCalcFavorPerTurnFromAlliances", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromAlliances");
    hks_pushnamedcclosure(L, lGetGrievancesAgainst, 0, "lGetGrievancesAgainst", 0);
    lua_setfield(L, t, "GetGrievancesAgainst");
}

} // namespace GameCore::Cache::Lua::XP2
