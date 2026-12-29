#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderModManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderModManager.inl"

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
