#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameGossipManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b210
const char * IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }

// Linux XP2 RVA 0x278ec00
void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278eb90
void IGameGossipManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.cpp",
            26, 51, 0) IGameGossipManager());
    }
}

// Linux XP2 RVA 0x278ec10
void IGameGossipManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetRecentVisibleGossipStrings, 0, "lGetRecentVisibleGossipStrings", 0);
    lua_setfield(L, t, "GetRecentVisibleGossipStrings");
}

} // namespace GameCore::Cache::Lua
