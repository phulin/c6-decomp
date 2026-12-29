#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityDistricts.h"
namespace GameCore::Cache::Lua {
inline const char * ICityDistricts::GetTypeName() { return "CacheCityDistricts"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
namespace GameCore::Cache::Lua {
inline void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lHasDistrict(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::HasDistrict);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumZonedDistrictsRequiringPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumAllowedDistrictsRequiringPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lIsContaminated(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::IsContaminated);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumDistricts);
}
}
