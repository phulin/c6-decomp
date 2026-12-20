#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb6e0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2ceb750
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetFavor, 0, "lGetFavor", 0);
    lua_setfield(L, t, "GetFavor");
    hks_pushnamedcclosure(L, lChangeFavor, 0, "lChangeFavor", 0);
    lua_setfield(L, t, "ChangeFavor");
    hks_pushnamedcclosure(L, lGetFavorPerTurn, 0, "lGetFavorPerTurn", 0);
    lua_setfield(L, t, "GetFavorPerTurn");
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromAlliances, 0, "lCalcFavorPerTurnFromAlliances", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromAlliances");
}

} // namespace GameCore::Lua::XP2
