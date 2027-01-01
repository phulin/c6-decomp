#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayer.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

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

// Linux XP2 RVA 0x2813390
int32 IPlayer::lGetFavorPerTurn(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        const auto favorPerTurn = playerInstance->GetFavorPerTurn();
        lua_pushinteger(L, favorPerTurn.AsInt());
        return 1;
    }
    return 0;
}


int32 IPlayer::lGetFavorPerTurnToolTip(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        lua_pushstring(L, player->GetFavorPerTurnToolTip().c_str());
        return 1;
    }
    return 0;
}


// Linux XP2 RVA 0x28131c0
int32 IPlayer::lGetAgendasAndVisibilities(lua_State * L) {
    const auto* pkInstance = GetPlayerInstance(L);
    const auto kAgendas = pkInstance->GetAgendas();
    const auto kVisibilities = pkInstance->GetAgendaVisibilities();
    if (kAgendas.size() != kVisibilities.size()) {
        return 0;
    } else {
        lua_createtable(L, kAgendas.size(), 0);
        int i = 1;
        auto& kManager = Player::Manager::GetInstance();
        for (uint j = 0; j < kAgendas.size(); ++j) {
            if (kAgendas[j] != AgendaTypes::NO_AGENDUM) {
                lua_createtable(L, 0, 2);
                lua_pushinteger(L, static_cast<int>(kAgendas[j]));
                lua_setfield(L, -2, "Agenda");

                lua_pushinteger(L, static_cast<int>(kVisibilities[j]));
                lua_setfield(L, -2, "Visibility");
                lua_rawseti(L, -2, i++);
            }
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
namespace GameCore::Cache::Lua::XP2 {

void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_IPlayer.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_IPlayer.cpp"),
            26, 51, 0) IPlayer());
    XP1::IPlayer::Register(L);
}

} // namespace GameCore::Cache::Lua::XP2
