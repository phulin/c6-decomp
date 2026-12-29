#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildings.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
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
