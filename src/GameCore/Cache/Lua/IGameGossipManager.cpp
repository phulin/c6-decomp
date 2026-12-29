#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameGossipManager.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x278eb90
void IGameGossipManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGameGossipManager.cpp"),
            26, 51, 0) IGameGossipManager());
    }
}

// Linux XP2 RVA 0x278ec10
void IGameGossipManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetRecentVisibleGossipStrings, 0, "lGetRecentVisibleGossipStrings", 0);
    lua_setfield(L, t, "GetRecentVisibleGossipStrings");
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
#include "auto/GameCore/Cache/Game/Gossip/OccurenceString.inl"
namespace GameCore::Cache::Lua {

int32 IGameGossipManager::lGetRecentVisibleGossipStrings(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const int turn = lua_tointeger(L, 2);
    auto* viewer = IPlayer::GetPlayerInstance(L, 3);
    auto* other = viewer && lua_gettop(L) >= 4 ? IPlayer::GetPlayerInstance(L, 4) : nullptr;
    auto viewed = other ? other->GetID() : PlayerTypes::NO_PLAYER;
    lua_createtable(L, 0, 0);
    if (!viewer) return 1;
    int index = 1;
    for (auto& entry : manager->GetVisibleGossipStrings(viewer->GetID(), viewed)) {
        if (static_cast<int>(entry.GetTurn()) < turn) break;
        lua_createtable(L, 2, 0);
        lua_pushstring(L, entry.GetShort().toUTF8());
        lua_rawseti(L, -2, 1);
        lua_pushinteger(L, entry.GetTurn());
        lua_rawseti(L, -2, 2);
        lua_pushinteger(L, entry.GetType());
        lua_rawseti(L, -2, 3);
        lua_pushinteger(L, static_cast<int>(viewed));
        lua_rawseti(L, -2, 4);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
