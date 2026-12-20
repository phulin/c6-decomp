#include "GameCore/Lua/XP2/IGameDiplomacy.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb120
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGameDiplomacy>();
}

// Linux XP2 RVA 0x2ceb190
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetGrievanceLogEntries, 0, "lGetGrievanceLogEntries", 0);
    lua_setfield(L, t, "GetGrievanceLogEntries");
    hks_pushnamedcclosure(L, lGetGrievanceChangePerTurn, 0, "lGetGrievanceChangePerTurn", 0);
    lua_setfield(L, t, "GetGrievanceChangePerTurn");
    hks_pushnamedcclosure(L, lGetGrievanceChangeTooltip, 0, "lGetGrievanceChangeTooltip", 0);
    lua_setfield(L, t, "GetGrievanceChangeTooltip");
}

} // namespace GameCore::Lua::XP2
