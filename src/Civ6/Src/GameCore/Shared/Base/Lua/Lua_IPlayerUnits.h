#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Units; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units> {
public:
    // XP2 declaration 0x2cde050
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cde490
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cde2a0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cde210
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2cde2d0
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cde310
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x2cde360
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2cde440
    static int32 lDestroy(lua_State * L);
    // XP2 declaration 0x2cde4a0
    static int32 lIsBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4b0
    static int32 lSetBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4c0
    static int32 lRecomputeCost(lua_State * L);
    // XP2 declaration 0x2cde4d0
    static int32 lRecomputeAllCosts(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeCost(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeCost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeAllCosts(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeAllCosts);
}
}
namespace GameCore::Lua {
inline const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }
}
namespace GameCore::Lua {
inline void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lIsBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::IsBuildDisabled);
}
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lSetBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::SetBuildDisabled);
}
}
