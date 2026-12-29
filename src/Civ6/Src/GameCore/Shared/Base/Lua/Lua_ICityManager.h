#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager> {
public:
    // XP2 declaration 0x2ca57e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ca5f50
    static const char * GetInstanceName();
    // XP2 declaration 0x2ca5850
    static GameCore::City::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca5860
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca5950
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2ca5a00
    static int32 lGetCityAt(lua_State * L);
    // XP2 declaration 0x2ca5a60
    static int32 lDestroyCity(lua_State * L);
    // XP2 declaration 0x2ca5b30
    static int32 lTransferCity(lua_State * L);
    // XP2 declaration 0x2ca5ba0
    static int32 lTransferCityToFreeCities(lua_State * L);
    // XP2 declaration 0x2ca5c00
    static int32 lSetAsCapital(lua_State * L);
    // XP2 declaration 0x2ca5c30
    static int32 lSetAsOriginalCapital(lua_State * L);
    static int32 lGetFreeCityAt(lua_State *);
    // XP2 declaration 0x2ca5c60
    static int32 lGetDistrict(lua_State * L);
    // XP2 declaration 0x2ca5d10
    static int32 lGetDistrictAt(lua_State * L);
    // XP2 declaration 0x2ca5d70
    static int32 lDestroyDistrict(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * ICityManager::GetInstanceName() { return "CityManager"; }
}
