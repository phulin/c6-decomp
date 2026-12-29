#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Stats; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> {
public:
    // XP2 declaration 0x2cdc5a0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdc620
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdc610
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6240
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdc820
    static int32 lGetNumCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc9d0
    static int32 lGetNumMyCitiesFollowingSpecificReligion(lua_State * L);
    // XP2 declaration 0x2cdc860
    static int32 lGetNumFollowers(lua_State * L);
    // XP2 declaration 0x2cdc8a0
    static int32 lGetNumForeignCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc8e0
    static int32 lGetNumForeignFollowers(lua_State * L);
    // XP2 declaration 0x2cdc9e0
    static int32 lGetNumBeliefsInReligion(lua_State * L);
    // XP2 declaration 0x2cdc920
    static int32 lGetNumDistrictsFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc970
    static int32 lGetNumCitiesFollowingReligionWithWonder(lua_State * L);
    // XP2 declaration 0x2cdc9f0
    static int32 lUpdateMaxMeleeStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca00
    static int32 lUpdateMaxRangedStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca10
    static int32 lUpdateMaxBombardStrengthTrained(lua_State * L);
};

} // namespace GameCore::Lua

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
