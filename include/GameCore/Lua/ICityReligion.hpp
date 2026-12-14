#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetNumFollowers(lua_State * L);
    static int32_t lAddOneFollower(lua_State * L);
    static int32_t lSetAllCityToReligion(lua_State * L);
    static int32_t lAddReligiousPressure(lua_State * L);
    static int32_t lRemoveOtherReligions(lua_State * L);
    static int32_t lRemovePressureOneReligion(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca6320
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2ca6330
    static const char* GetTypeName() { return "CityReligion"; }
protected:
    static int32_t lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x2ca6350
    static int32_t lGetActivePantheon(lua_State * L);
};

} // namespace GameCore::Lua
