#include "GameCore/Cache/Lua/IUnitAbility.hpp"
#include "GameCore/Cache/Unit/Ability.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6b0
const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }

// Linux XP2 RVA 0x27af7b0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27af740
void IUnitAbility::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IUnitAbility>();
}

// Linux XP2 RVA 0x27af7c0
void IUnitAbility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetAbilities, 0, "lGetAbilities", 0);
    lua_setfield(L, t, "GetAbilities");
}

} // namespace GameCore::Cache::Lua
