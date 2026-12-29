#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayer.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"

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

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813360
int32 IPlayer::lGetFavor(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        lua_pushinteger(L, playerInstance->GetFavor());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2813450
int32 IPlayer::lGetFavorEnteringCongress(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        lua_pushinteger(L, playerInstance->GetFavorEnteringCongress());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813390
int32 IPlayer::lGetFavorPerTurn(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        lua_pushinteger(L, playerInstance->GetFavorPerTurn().AsInt());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP2

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP2 {

int32 IPlayer::lGetFavorPerTurnToolTip(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    lua_pushstring(L, player->GetFavorPerTurnToolTip().c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP2 {

int32 IPlayer::lGetAgendasAndVisibilities(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    const auto& agendas = player->GetAgendas();
    const auto& visibility = player->GetAgendaVisibilities();
    if (agendas.size() != visibility.size()) return 0;
    lua_createtable(L, agendas.size(), 0);
    int next = 1;
    for (uint i = 0; i < agendas.size(); ++i) {
        if (static_cast<int>(agendas[i]) == -1) continue;
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(agendas[i]));
        lua_setfield(L, -2, "Agenda");
        lua_pushinteger(L, static_cast<int>(visibility[i]));
        lua_setfield(L, -2, "Visibility");
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Cache::Lua::XP2 {

void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IPlayer.cpp"),
            26, 51, 0) IPlayer());
    XP1::IPlayer::Register(L);
}

} // namespace GameCore::Cache::Lua::XP2
#endif
