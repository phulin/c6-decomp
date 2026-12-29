#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.parts/OccurenceString.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.inl"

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
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.parts/OccurenceString.auto.inl"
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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278ec00
void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
