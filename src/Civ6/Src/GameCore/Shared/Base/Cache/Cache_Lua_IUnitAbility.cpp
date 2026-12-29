#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitAbility.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af740
void IUnitAbility::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IUnitAbility.cpp)", "Shared/Base/Cache/Cache_Lua_IUnitAbility.cpp"),
            25, 51, 0) IUnitAbility());
    }
}

// Linux XP2 RVA 0x27af7c0
void IUnitAbility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetAbilities, 0, "lGetAbilities", 0);
    lua_setfield(L, t, "GetAbilities");
}

// Linux XP2 RVA 0x27af800
int32 IUnitAbility::lGetAbilities(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    ::Types::Vector<UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>> values;
    values = unit->GetAbilities();
    lua_createtable(L, values.size(), 0);
    int index = 1;
    for (auto value : values) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x27af7b0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
