#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> {
public:
    // XP2 declaration 0x277ef60
    static void Register(lua_State * L);
    // XP2 declaration 0x277efe0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277efd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e90
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277f180
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x277f4c0
    static int32 lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x277f4d0
    static int32 lGetActivePantheon(lua_State * L);
    // XP2 declaration 0x277f1b0
    static int32 lGetReligionsInCity(lua_State * L);
    // XP2 declaration 0x277f300
    static int32 lGetReligiousPressureSources(lua_State * L);
    // XP2 declaration 0x277f4e0
    static int32 lGetPressureFromCity(lua_State * L);
    // XP2 declaration 0x277f4f0
    static int32 lGetTotalPressureOnCity(lua_State * L);
    // XP2 declaration 0x277f500
    static int32 lGetNextReligion(lua_State * L);
    // XP2 declaration 0x277f510
    static int32 lGetTurnsToNextReligion(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * ICityReligion::GetTypeName() { return "CacheCityReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
namespace GameCore::Cache::Lua {
inline void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetMajorityReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetActivePantheon(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetActivePantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetPressureFromCity(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetPressureFromCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetTotalPressureOnCity(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetTotalPressureOnCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetNextReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetNextReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetTurnsToNextReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetTurnsToNextReligion);
}
}
