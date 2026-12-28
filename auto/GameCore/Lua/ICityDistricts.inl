#pragma once
#include "GameCore/Lua/ICityDistricts.hpp"
#include "lua_State.hpp"
#include "GameCore/City/Districts.hpp"
namespace GameCore::Lua {
inline const char * ICityDistricts::GetTypeName() { return "CityDistricts"; }
}
namespace GameCore::Lua {
inline void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetNumDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistricts);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetNumDistrictsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistrictsOfType);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetPrereqDistrictPlotID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetPrereqDistrictPlotID);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lHasDistrict(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::HasDistrict);
}
}
