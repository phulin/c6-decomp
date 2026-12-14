#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion> {
public:
    // XP2 declaration 0x2ca5f60
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca60d0
    static int32_t lGetNumFollowers(lua_State * L);
    // XP2 declaration 0x2ca6120
    static int32_t lAddOneFollower(lua_State * L);
    // XP2 declaration 0x2ca6160
    static int32_t lSetAllCityToReligion(lua_State * L);
    // XP2 declaration 0x2ca61a0
    static int32_t lAddReligiousPressure(lua_State * L);
    // XP2 declaration 0x2ca6230
    static int32_t lRemoveOtherReligions(lua_State * L);
    // XP2 declaration 0x2ca62a0
    static int32_t lRemovePressureOneReligion(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca6320
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2ca6330
    static const char* GetTypeName() { return "CityReligion"; }
protected:
    // XP2 declaration 0x2ca6340
    static int32_t lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x2ca6350
    static int32_t lGetActivePantheon(lua_State * L);
};

} // namespace GameCore::Lua
