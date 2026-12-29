#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityGrowth.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
namespace GameCore::Lua {
inline void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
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
