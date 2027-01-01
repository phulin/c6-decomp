#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "EASTL/list.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278eb90
void IGameGossipManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IGameGossipManager.cpp)", "Shared/Base/Cache/Cache_Lua_IGameGossipManager.cpp"),
            26, 51, 0) IGameGossipManager());
    }
}

// Linux XP2 RVA 0x278ec10
void IGameGossipManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetRecentVisibleGossipStrings, 0, "lGetRecentVisibleGossipStrings", 0);
    lua_setfield(L, t, "GetRecentVisibleGossipStrings");
}

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278ec50
int32 IGameGossipManager::lGetRecentVisibleGossipStrings(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);

    int nEarliestTurn = lua_tointeger(L, 2);

    const auto* pkPlayer = IPlayer::GetPlayerInstance(L, 3);
    if (pkPlayer) {
        PlayerTypes eOtherPlayer = PlayerTypes::NO_PLAYER;
        if (lua_gettop(L) >= 4) {
            const auto* pkOtherPlayer = IPlayer::GetPlayerInstance(L, 4);
            if (pkOtherPlayer) {
                eOtherPlayer = pkOtherPlayer->GetID();
            }
        }

        lua_createtable(L, 0, 0);
        const int ResultsTableIndex = lua_gettop(L);

        auto& kList = pkInstance->GetVisibleGossipStrings(pkPlayer->GetID(), eOtherPlayer);

        int iCount = 0;
        for (auto itr = kList.begin(); itr != kList.end(); ++itr) {
            if (static_cast<int>(itr->GetTurn()) < nEarliestTurn) {
                break;
            }

            lua_createtable(L, 2, 0);
            const int GossipTableIndex = lua_gettop(L);

            lua_pushstring(L, itr->GetShort().toUTF8());
            lua_rawseti(L, GossipTableIndex, 1);

            lua_pushinteger(L, itr->GetTurn());
            lua_rawseti(L, GossipTableIndex, 2);

            lua_pushinteger(L, itr->GetType());
            lua_rawseti(L, GossipTableIndex, 3);

            lua_pushinteger(L, static_cast<int>(eOtherPlayer));
            lua_rawseti(L, GossipTableIndex, 4);

            lua_rawseti(L, ResultsTableIndex, ++iCount);
        }
    } else {
        lua_createtable(L, 0, 0);
    }

    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278ec00
void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
