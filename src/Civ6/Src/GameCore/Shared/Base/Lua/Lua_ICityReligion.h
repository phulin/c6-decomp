#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion> {
public:
    // XP2 declaration 0x2ca5f60
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca6320
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca6330
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca6340
    static int32 lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x2ca6350
    static int32 lGetActivePantheon(lua_State * L);
    // XP2 declaration 0x2ca60d0
    static int32 lGetNumFollowers(lua_State * L);
    // XP2 declaration 0x2ca6120
    static int32 lAddOneFollower(lua_State * L);
    // XP2 declaration 0x2ca6160
    static int32 lSetAllCityToReligion(lua_State * L);
    // XP2 declaration 0x2ca61a0
    static int32 lAddReligiousPressure(lua_State * L);
    // XP2 declaration 0x2ca6230
    static int32 lRemoveOtherReligions(lua_State * L);
    // XP2 declaration 0x2ca62a0
    static int32 lRemovePressureOneReligion(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

namespace GameCore::Lua {
inline int32 ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetMajorityReligion);
}
}
namespace GameCore::Lua {
inline int32 ICityReligion::lGetActivePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Religion::GetActivePantheon);
}
}
