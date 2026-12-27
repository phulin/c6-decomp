#include "GameCore/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IPlayerVisibilityManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf280
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

// Linux XP2 RVA 0x2ce9660
const char * IPlayerVisibilityManager::GetInstanceName() { return "PlayerVisibilityManager"; }

} // namespace GameCore::Lua
