#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Power; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityPower : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power> {
public:
    // XP2 declaration 0x277c9a0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277e6b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x277edc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277e820
    static int32 lGetFreePower(lua_State * L);
    // XP2 declaration 0x277cbc0
    static int32 lGetFreePowerSources(lua_State * L);
    // XP2 declaration 0x277e830
    static int32 lGetTemporaryPower(lua_State * L);
    // XP2 declaration 0x277d650
    static int32 lGetTemporaryPowerSources(lua_State * L);
    // XP2 declaration 0x277e840
    static int32 lGetRequiredPower(lua_State * L);
    // XP2 declaration 0x277d930
    static int32 lGetRequiredPowerSources(lua_State * L);
    // XP2 declaration 0x277e850
    static int32 lGetMissingPower(lua_State * L);
    // XP2 declaration 0x277dc60
    static int32 lGetGeneratedPowerSources(lua_State * L);
    // XP2 declaration 0x277e860
    static int32 lIsFullyPowered(lua_State * L);
    // XP2 declaration 0x277e870
    static int32 lIsFullyPoweredByActiveProject(lua_State * L);
    // XP2 declaration 0x277df40
    static int32 lGetPlotsProvidingPower(lua_State * L);
    // XP2 declaration 0x277e480
    static int32 lGetPlotsCoveredByRegionalPower(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
namespace GameCore::Cache::Lua {
inline void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * ICityPower::GetTypeName() { return "CacheCityPower"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetFreePower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetFreePower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetMissingPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetMissingPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetRequiredPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetRequiredPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetTemporaryPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetTemporaryPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lIsFullyPowered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPowered);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lIsFullyPoweredByActiveProject(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPoweredByActiveProject);
}
}
