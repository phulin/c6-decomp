#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28134d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerCulture.cpp",
            24, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x2813540
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayerCulture::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetTurnsUntilDominant, 0, "lGetTurnsUntilDominant", 0);
    lua_setfield(L, t, "GetTurnsUntilDominant");
    hks_pushnamedcclosure(L, lGetTurnsUntilVictory, 0, "lGetTurnsUntilVictory", 0);
    lua_setfield(L, t, "GetTurnsUntilVictory");
    hks_pushnamedcclosure(L, lCanPolicyBeSlotted, 0, "lCanPolicyBeSlotted", 0);
    lua_setfield(L, t, "CanPolicyBeSlotted");
    hks_pushnamedcclosure(L, lIsPolicyBanned, 0, "lIsPolicyBanned", 0);
    lua_setfield(L, t, "IsPolicyBanned");
    hks_pushnamedcclosure(L, lIsEverAutoThemable, 0, "lIsEverAutoThemable", 0);
    lua_setfield(L, t, "IsEverAutoThemable");
    hks_pushnamedcclosure(L, lIsAutoThemedEligible, 0, "lIsAutoThemedEligible", 0);
    lua_setfield(L, t, "IsAutoThemedEligible");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813810
int32 IPlayerCulture::lIsEverAutoThemable(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::IsEverAutoThemable);
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28136b0
int32 IPlayerCulture::lGetTurnsUntilVictory(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsUntilVictory());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28136e0
int32 IPlayerCulture::lCanPolicyBeSlotted(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanPolicyBeSlotted(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2813660
int32 IPlayerCulture::lGetTurnsUntilDominant(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetTurnsUntilDominant(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x28137a0
int32 IPlayerCulture::lIsAutoThemedEligible(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsEverAutoThemable(static_cast<GameCore::BuildingTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2813740
int32 IPlayerCulture::lIsPolicyBanned(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyBanned(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
