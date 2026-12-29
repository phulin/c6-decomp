#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Growth; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityGrowth : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth> {
public:
    // XP2 declaration 0x2ca52b0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca5500
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca5510
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca5520
    static int32 lGetTurnsUntilGrowth(lua_State * L);
    // XP2 declaration 0x2ca5530
    static int32 lGetFoodSurplus(lua_State * L);
    // XP2 declaration 0x2ca5540
    static int32 lGetHousing(lua_State * L);
    // XP2 declaration 0x2ca5550
    static int32 lGetHousingFromWater(lua_State * L);
    // XP2 declaration 0x2ca5560
    static int32 lGetHousingFromBuildings(lua_State * L);
    // XP2 declaration 0x2ca5570
    static int32 lGetHousingFromImprovements(lua_State * L);
    // XP2 declaration 0x2ca5580
    static int32 lGetHousingFromDistricts(lua_State * L);
    // XP2 declaration 0x2ca5590
    static int32 lGetHousingFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55a0
    static int32 lGetAmenities(lua_State * L);
    // XP2 declaration 0x2ca55b0
    static int32 lGetAmenitiesFromLuxuries(lua_State * L);
    // XP2 declaration 0x2ca55c0
    static int32 lGetAmenitiesFromEntertainment(lua_State * L);
    // XP2 declaration 0x2ca55d0
    static int32 lGetAmenitiesFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55e0
    static int32 lGetHappiness(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

namespace GameCore::Lua {
inline int32 ICityGrowth::lGetAmenities(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenities);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromCivics);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromEntertainment);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromLuxuries);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetFoodSurplus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetFoodSurplus);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHappiness(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHappiness);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousing(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousing);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromBuildings);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromCivics);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromDistricts);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromImprovements);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetHousingFromWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromWater);
}
}
namespace GameCore::Lua {
inline int32 ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetTurnsUntilGrowth);
}
}
