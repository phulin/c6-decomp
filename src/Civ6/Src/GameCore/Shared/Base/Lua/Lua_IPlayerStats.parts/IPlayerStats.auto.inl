#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
namespace GameCore::Lua {
inline const char * IPlayerStats::GetTypeName() { return "PlayerStats"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
namespace GameCore::Lua {
inline void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State * L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumMyCitiesFollowingSpecificReligion);
}
}
namespace GameCore::Lua {
inline int32 IPlayerStats::lGetNumBeliefsInReligion(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumBeliefsInReligion);
}
}
namespace GameCore::Lua {
inline int32 IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxMeleeStrengthTrained);
}
}
namespace GameCore::Lua {
inline int32 IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxRangedStrengthTrained);
}
}
namespace GameCore::Lua {
inline int32 IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxBombardStrengthTrained);
}
}
