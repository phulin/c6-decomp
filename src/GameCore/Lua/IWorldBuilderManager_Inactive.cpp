#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IWorldBuilderManager_Inactive.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d411b0
WorldBuilder::Manager* IWorldBuilderManager_Inactive::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}

// Linux XP2 RVA 0x2ce9f50
const char * IWorldBuilderManager_Inactive::GetInstanceName() { return "WorldBuilder"; }

// Linux XP2 RVA 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsActive, "IsActive");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42100
int32 IWorldBuilderManager_Inactive::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}

} // namespace GameCore::Lua
