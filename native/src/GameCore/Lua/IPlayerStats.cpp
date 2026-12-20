#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Player/Stats.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6240
const char * IPlayerStats::GetTypeName() { return "PlayerStats"; }

// Linux XP2 RVA 0x2cdc610
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdc9d0
int32 IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State * L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumMyCitiesFollowingSpecificReligion);
}

} // namespace GameCore::Lua
