#include "GameCore/Lua/ICityDistricts.hpp"
#include "GameCore/City/Districts.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/ICityDistricts.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30b0
const char * ICityDistricts::GetTypeName() { return "CityDistricts"; }

// Linux XP2 RVA 0x2ca4c90
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca4720
void ICityDistricts::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPrereqDistrictPlotID, 0, "lGetPrereqDistrictPlotID", 0);
    lua_setfield(L, t, "GetPrereqDistrictPlotID");
    hks_pushnamedcclosure(L, lGetDistrictLocation, 0, "lGetDistrictLocation", 0);
    lua_setfield(L, t, "GetDistrictLocation");
    hks_pushnamedcclosure(L, lGetNumDistricts, 0, "lGetNumDistricts", 0);
    lua_setfield(L, t, "GetNumDistricts");
    hks_pushnamedcclosure(L, lGetNumDistrictsOfType, 0, "lGetNumDistrictsOfType", 0);
    lua_setfield(L, t, "GetNumDistrictsOfType");
    hks_pushnamedcclosure(L, lHasDistrict, 0, "lHasDistrict", 0);
    lua_setfield(L, t, "HasDistrict");
    hks_pushnamedcclosure(L, lGetDistrict, 0, "lGetDistrict", 0);
    lua_setfield(L, t, "GetDistrict");
    hks_pushnamedcclosure(L, lGetDistrictByType, 0, "lGetDistrictByType", 0);
    lua_setfield(L, t, "GetDistrictByType");
    hks_pushnamedcclosure(L, lGetDistrictByIndex, 0, "lGetDistrictByIndex", 0);
    lua_setfield(L, t, "GetDistrictByIndex");
    hks_pushnamedcclosure(L, lGetDistrictByID, 0, "lGetDistrictByID", 0);
    lua_setfield(L, t, "GetDistrictByID");
    hks_pushnamedcclosure(L, lGetDistrictAtLocation, 0, "lGetDistrictAtLocation", 0);
    lua_setfield(L, t, "GetDistrictAtLocation");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lSetDistrictPillaged, 0, "lSetDistrictPillaged", 0);
    lua_setfield(L, t, "SetDistrictPillaged");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4cb0
int32 ICityDistricts::lGetNumDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistricts);
}

// Linux XP2 RVA 0x2ca4cc0
int32 ICityDistricts::lGetNumDistrictsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistrictsOfType);
}

// Linux XP2 RVA 0x2ca4ca0
int32 ICityDistricts::lGetPrereqDistrictPlotID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetPrereqDistrictPlotID);
}

// Linux XP2 RVA 0x2ca4cd0
int32 ICityDistricts::lHasDistrict(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::HasDistrict);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca49e0
int32 ICityDistricts::lGetDistrict(lua_State * L) {
    return lGetDistrictByType(L);
}

} // namespace GameCore::Lua
