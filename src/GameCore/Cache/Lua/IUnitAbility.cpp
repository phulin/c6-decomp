#include "GameCore/Cache/Lua/IUnitAbility.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Ability.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/Unit/Ability.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6b0
const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }

// Linux XP2 RVA 0x27af7b0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27af740
void IUnitAbility::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitAbility.cpp",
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
    Types::Vector<UnitAbilityTypes, Types::LinearAlloc::Default<1, 0>> values;
    values = unit->GetAbilities();
    lua_createtable(L, values.size(), 0);
    int index = 1;
    for (auto value : values) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
