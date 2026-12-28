#pragma once
#include "GameCore/Lua/ICityBuildings.hpp"
#include "lua_State.hpp"
#include "GameCore/City/Buildings.inl"
#include "GameCore/City/Buildings.hpp"
namespace GameCore::Lua {
inline const char * ICityBuildings::GetTypeName() { return "CityBuildings"; }
}
namespace GameCore::Lua {
inline void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lGetBuildingLocation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::GetBuildingLocation);
}
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::GetBuildingMaintenance);
}
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lHasBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::HasBuilding);
}
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lIsPillaged(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::IsPillaged);
}
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lRemoveBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::RemoveBuilding);
}
}
namespace GameCore::Lua {
inline int32 ICityBuildings::lSetPillaged(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::SetPillaged);
}
}
