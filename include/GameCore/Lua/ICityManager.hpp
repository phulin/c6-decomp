#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager> {
public:
    // XP2 declaration 0x2ca57e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ca5850
    static GameCore::City::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca5860
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca5950
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2ca5a00
    static int32_t lGetCityAt(lua_State * L);
    // XP2 declaration 0x2ca5a60
    static int32_t lDestroyCity(lua_State * L);
    // XP2 declaration 0x2ca5b30
    static int32_t lTransferCity(lua_State * L);
    // XP2 declaration 0x2ca5ba0
    static int32_t lTransferCityToFreeCities(lua_State * L);
    // XP2 declaration 0x2ca5c00
    static int32_t lSetAsCapital(lua_State * L);
    // XP2 declaration 0x2ca5c30
    static int32_t lSetAsOriginalCapital(lua_State * L);
    // XP2 declaration 0x2ca5c60
    static int32_t lGetDistrict(lua_State * L);
    // XP2 declaration 0x2ca5d10
    static int32_t lGetDistrictAt(lua_State * L);
    // XP2 declaration 0x2ca5d70
    static int32_t lDestroyDistrict(lua_State * L);
public:
    // XP2 declaration 0x2ca5e40
    ICityManager();
    // Linux XP2 RVA 0x2ca5f50
    static const char* GetInstanceName() { return "CityManager"; }
};

} // namespace GameCore::Lua
