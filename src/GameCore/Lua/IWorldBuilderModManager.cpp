#include "GameCore/Lua/IWorldBuilderModManager.hpp"
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IWorldBuilderModManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42230
const char * IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }

// Linux XP2 RVA 0x2d464a0
void IWorldBuilderModManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d45ef0
void IWorldBuilderModManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLanguageByIndex, 0, "lGetLanguageByIndex", 0);
    lua_setfield(L, t, "GetLanguageByIndex");
    hks_pushnamedcclosure(L, lGetKeyStringPairByIndex, 0, "lGetKeyStringPairByIndex", 0);
    lua_setfield(L, t, "GetKeyStringPairByIndex");
    hks_pushnamedcclosure(L, lSetKeyStringPairByIndex, 0, "lSetKeyStringPairByIndex", 0);
    lua_setfield(L, t, "SetKeyStringPairByIndex");
    hks_pushnamedcclosure(L, lGetString, 0, "lGetString", 0);
    lua_setfield(L, t, "GetString");
    hks_pushnamedcclosure(L, lSetString, 0, "lSetString", 0);
    lua_setfield(L, t, "SetString");
    hks_pushnamedcclosure(L, lRemoveString, 0, "lRemoveString", 0);
    lua_setfield(L, t, "RemoveString");
}

} // namespace GameCore::Lua
