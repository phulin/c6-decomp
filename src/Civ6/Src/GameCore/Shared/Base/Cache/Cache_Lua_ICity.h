#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance> {
public:
    // XP2 declaration 0x2770fd0
    static void Register(lua_State * L);
    // XP2 declaration 0x2771050
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2771040
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2770fc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2771d50
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2771d60
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2771670
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2771d70
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2771cf0
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2771d80
    static int32 lGetDistrictID(lua_State * L);
    // XP2 declaration 0x2771d90
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2771da0
    static int32 lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2771db0
    static int32 lGetOwnerBeforeOccupation(lua_State * L);
    // XP2 declaration 0x2771dc0
    static int32 lGetPopulation(lua_State * L);
    // XP2 declaration 0x2771dd0
    static int32 lIsCapital(lua_State * L);
    // XP2 declaration 0x2771de0
    static int32 lIsOriginalCapital(lua_State * L);
    // XP2 declaration 0x2771df0
    static int32 lIsOccupied(lua_State * L);
    // XP2 declaration 0x2771e00
    static int32 lCanRaze(lua_State * L);
    // XP2 declaration 0x2771e10
    static int32 lGetJustConqueredFrom(lua_State * L);
    // XP2 declaration 0x27719d0
    static int32 lGetLastTransferType(lua_State * L);
    // XP2 declaration 0x27717f0
    static int32 lGetBuildings(lua_State * L);
    // XP2 declaration 0x2771820
    static int32 lGetBuildQueue(lua_State * L);
    // XP2 declaration 0x2771850
    static int32 lGetCitizens(lua_State * L);
    // XP2 declaration 0x2771880
    static int32 lGetDistricts(lua_State * L);
    // XP2 declaration 0x27718b0
    static int32 lGetGold(lua_State * L);
    // XP2 declaration 0x27718e0
    static int32 lGetGrowth(lua_State * L);
    // XP2 declaration 0x2771910
    static int32 lGetCulture(lua_State * L);
    // XP2 declaration 0x2771940
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2771970
    static int32 lGetTrade(lua_State * L);
    // XP2 declaration 0x27719a0
    static int32 lGetCityAI(lua_State * L);
    // XP2 declaration 0x27716b0
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x27716e0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x27717a0
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x2771a00
    static int32 lGetYield(lua_State * L);
    // XP2 declaration 0x2771a60
    static int32 lGetYieldToolTip(lua_State * L);
    // XP2 declaration 0x2771ae0
    static int32 lGetBuildingYield(lua_State * L);
    // XP2 declaration 0x2771b70
    static int32 lGetBuildingPotentialYield(lua_State * L);
    // XP2 declaration 0x2771c10
    static int32 lGetAmenityAdvice(lua_State * L);
    // XP2 declaration 0x2771c80
    static int32 lGetHousingAdvice(lua_State * L);
};

inline const char * ICity::GetTypeName() { return "CacheCity"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetX);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetY);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetDistrictID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetDistrictID);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOriginalOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOwnerBeforeOccupation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwnerBeforeOccupation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsCapital);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsOriginalCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOriginalCapital);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsOccupied(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOccupied);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lCanRaze(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::CanRaze);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetJustConqueredFrom(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetJustConqueredFrom);
}
}
