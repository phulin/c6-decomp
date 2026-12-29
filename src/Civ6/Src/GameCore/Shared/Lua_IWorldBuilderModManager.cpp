#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderModManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2d464a0
void IWorldBuilderModManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
