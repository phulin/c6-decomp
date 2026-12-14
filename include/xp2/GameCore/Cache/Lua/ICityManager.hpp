#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager">> {
public:
    // XP2 declaration 0x277bc10
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277bc80
    // DWARF: static GameCore::Cache::City::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::City::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x277bc90
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x277bd90
    // DWARF: static int32 lCanStartOperation(lua_State * L);
    static int32_t lCanStartOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277bf40
    // DWARF: static int32 lRequestOperation(lua_State * L);
    static int32_t lRequestOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277bfe0
    // DWARF: static int32 lGetOperationTargets(lua_State * L);
    static int32_t lGetOperationTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c0e0
    // DWARF: static int32 lCanStartCommand(lua_State * L);
    static int32_t lCanStartCommand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c290
    // DWARF: static int32 lRequestCommand(lua_State * L);
    static int32_t lRequestCommand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c330
    // DWARF: static int32 lGetCommandTargets(lua_State * L);
    static int32_t lGetCommandTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c430
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c4e0
    // DWARF: static int32 lGetCityAt(lua_State * L);
    static int32_t lGetCityAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c540
    // DWARF: static int32 lGetDistrictAt(lua_State * L);
    static int32_t lGetDistrictAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c5a0
    // DWARF: static int32 lIsCity(lua_State * L);
    static int32_t lIsCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277c5e0
    // DWARF: static int32 lIsDistrict(lua_State * L);
    static int32_t lIsDistrict(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277c790
    ICityManager();
    // XP2 declaration 0x277c990
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
