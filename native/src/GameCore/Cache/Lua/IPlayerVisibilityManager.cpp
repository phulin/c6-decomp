#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa9a0
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

// Linux XP2 RVA 0x27aab70
const char * IPlayerVisibilityManager::GetInstanceName() { return "PlayerVisibilityManager"; }

// Linux XP2 RVA 0x27aa920
void IPlayerVisibilityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerVisibilityManager>();
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
