#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager> {
public:
    // XP2 declaration 0x277bc10
    static void Register(lua_State * L);
    // XP2 declaration 0x277bc80
    static GameCore::Cache::City::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x277bc90
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x277bd90
    static int32_t lCanStartOperation(lua_State * L);
    // XP2 declaration 0x277bf40
    static int32_t lRequestOperation(lua_State * L);
    // XP2 declaration 0x277bfe0
    static int32_t lGetOperationTargets(lua_State * L);
    // XP2 declaration 0x277c0e0
    static int32_t lCanStartCommand(lua_State * L);
    // XP2 declaration 0x277c290
    static int32_t lRequestCommand(lua_State * L);
    // XP2 declaration 0x277c330
    static int32_t lGetCommandTargets(lua_State * L);
    // XP2 declaration 0x277c430
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x277c4e0
    static int32_t lGetCityAt(lua_State * L);
    // XP2 declaration 0x277c540
    static int32_t lGetDistrictAt(lua_State * L);
    // XP2 declaration 0x277c5a0
    static int32_t lIsCity(lua_State * L);
    // XP2 declaration 0x277c5e0
    static int32_t lIsDistrict(lua_State * L);
public:
    // XP2 declaration 0x277c790
    ICityManager();
    // Linux XP2 RVA 0x277c990
    static const char* GetInstanceName() { return "CityManager"; }
};

} // namespace GameCore::Cache::Lua
