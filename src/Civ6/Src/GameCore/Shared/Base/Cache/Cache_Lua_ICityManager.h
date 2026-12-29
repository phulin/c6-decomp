#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager> {
public:
    // XP2 declaration 0x277bc10
    static void Register(lua_State * L);
    // XP2 declaration 0x277c990
    static const char * GetInstanceName();
    // XP2 declaration 0x277bc80
    static GameCore::Cache::City::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x277bc90
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x277bd90
    static int32 lCanStartOperation(lua_State * L);
    // XP2 declaration 0x277bf40
    static int32 lRequestOperation(lua_State * L);
    // XP2 declaration 0x277bfe0
    static int32 lGetOperationTargets(lua_State * L);
    // XP2 declaration 0x277c0e0
    static int32 lCanStartCommand(lua_State * L);
    // XP2 declaration 0x277c290
    static int32 lRequestCommand(lua_State * L);
    // XP2 declaration 0x277c330
    static int32 lGetCommandTargets(lua_State * L);
    // XP2 declaration 0x277c430
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x277c4e0
    static int32 lGetCityAt(lua_State * L);
    // XP2 declaration 0x277c540
    static int32 lGetDistrictAt(lua_State * L);
    // XP2 declaration 0x277c5a0
    static int32 lIsCity(lua_State * L);
    // XP2 declaration 0x277c5e0
    static int32 lIsDistrict(lua_State * L);
};

inline const char * ICityManager::GetInstanceName() { return "CityManager"; }
}
