#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Cities; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerCities : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities> {
public:
    // XP2 declaration 0x279ec40
    static void Register(lua_State * L);
    // XP2 declaration 0x279ecc0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x279ecb0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e980
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x279eee0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x279ee50
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x279ef10
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x279ef50
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x279efa0
    static int32 lGetCapitalCity(lua_State * L);
    // XP2 declaration 0x279efd0
    static int32 lGetNextCapturedCity(lua_State * L);
    // XP2 declaration 0x279f000
    static int32 lGetFirstRangedAttackCity(lua_State * L);
    // XP2 declaration 0x279f030
    static int32 lFindClosest(lua_State * L);
    // XP2 declaration 0x279f0d0
    static int32 lIsCityWithinRange(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerCities::GetTypeName() { return "CachePlayerCities"; }
}
