#include "GameCore/Cache/Lua/XP2/IPlayer.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28130d0
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayer::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetAgendasAndVisibilities, 0, "lGetAgendasAndVisibilities", 0);
    lua_setfield(L, t, "GetAgendasAndVisibilities");
    hks_pushnamedcclosure(L, lGetFavor, 0, "lGetFavor", 0);
    lua_setfield(L, t, "GetFavor");
    hks_pushnamedcclosure(L, lGetFavorPerTurn, 0, "lGetFavorPerTurn", 0);
    lua_setfield(L, t, "GetFavorPerTurn");
    hks_pushnamedcclosure(L, lGetFavorPerTurnToolTip, 0, "lGetFavorPerTurnToolTip", 0);
    lua_setfield(L, t, "GetFavorPerTurnToolTip");
    hks_pushnamedcclosure(L, lGetFavorEnteringCongress, 0, "lGetFavorEnteringCongress", 0);
    lua_setfield(L, t, "GetFavorEnteringCongress");
}

} // namespace GameCore::Cache::Lua::XP2
