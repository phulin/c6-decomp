#include "GameCore/Lua/IWorldBuilderConfigurationManager.hpp"
#include "GameCore/WorldBuilder/Configuration/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IWorldBuilderConfigurationManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d408d0
void IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d40a60
const char * IWorldBuilderConfigurationManager::GetTypeName() { return "WorldBuilderConfigurationManager"; }

// Linux XP2 RVA 0x2d403a0
void IWorldBuilderConfigurationManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMapValues, 0, "lGetMapValues", 0);
    lua_setfield(L, t, "GetMapValues");
    hks_pushnamedcclosure(L, lGetMapValue, 0, "lGetMapValue", 0);
    lua_setfield(L, t, "GetMapValue");
    hks_pushnamedcclosure(L, lSetMapValue, 0, "lSetMapValue", 0);
    lua_setfield(L, t, "SetMapValue");
}

} // namespace GameCore::Lua
