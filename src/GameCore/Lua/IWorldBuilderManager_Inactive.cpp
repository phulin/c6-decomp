#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IWorldBuilderManager_Inactive.cpp.h"

namespace GameCore::Lua {





// Linux XP2 RVA 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsActive, "IsActive");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {



} // namespace GameCore::Lua
