#include "GameCore/Cache/Lua/IPlayerWMDs.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aab80
void IPlayerWMDs::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerWMDs>();
}

// Linux XP2 RVA 0x27aac00
void IPlayerWMDs::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetWeaponCount", lGetWeaponCount);
    GameCore::Lua::detail::setMethod(L, t, "CanDeployWMD", lCanDeployWMD);
}

// XP2 pending 0x27aac70
int32_t IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x27aac70: push   r14
    0x27aac72: push   rbx
    0x27aac73: push   rax
    0x27aac74: mov    rbx,rdi
    0x27aac77: mov    esi,0x1
    0x27aac7c: mov    edx,0x1
    0x27aac81: call   1e85de0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x27aac86: mov    r14,rax
    0x27aac89: mov    esi,0x2
    0x27aac8e: mov    rdi,rbx
    0x27aac91: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aac96: mov    rdi,r14
    0x27aac99: mov    esi,eax
    0x27aac9b: call   1ee4b50 <GameCore::Cache::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x27aaca0: mov    rdi,rbx
    0x27aaca3: mov    esi,eax
    0x27aaca5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aacaa: mov    eax,0x1
    0x27aacaf: add    rsp,0x8
    0x27aacb3: pop    rbx
    0x27aacb4: pop    r14
    0x27aacb6: ret
    */
    xp2::unimplemented(0x27aac70);
}

// XP2 pending 0x27aacc0
int32_t IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    /* XP2 assembly
    0x27aacc0: push   rbp
    0x27aacc1: push   r14
    0x27aacc3: push   rbx
    0x27aacc4: mov    rbx,rdi
    0x27aacc7: mov    esi,0x1
    0x27aaccc: mov    edx,0x1
    0x27aacd1: call   1e85de0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x27aacd6: mov    r14,rax
    0x27aacd9: mov    esi,0x2
    0x27aacde: mov    rdi,rbx
    0x27aace1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aace6: mov    ebp,eax
    0x27aace8: mov    rdi,r14
    0x27aaceb: mov    esi,ebp
    0x27aaced: call   1ee4b50 <GameCore::Cache::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x27aacf2: mov    rdi,rbx
    0x27aacf5: mov    esi,eax
    0x27aacf7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aacfc: mov    rdi,r14
    0x27aacff: mov    esi,ebp
    0x27aad01: call   1e2f500 <GameCore::Cache::Player::WMDs::CanDeployWMD(GameCore::WMDTypes) const@plt>
    0x27aad06: movzx  esi,al
    0x27aad09: mov    rdi,rbx
    0x27aad0c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aad11: mov    eax,0x1
    0x27aad16: pop    rbx
    0x27aad17: pop    r14
    0x27aad19: pop    rbp
    0x27aad1a: ret
    */
    xp2::unimplemented(0x27aacc0);
}

// Linux XP2 RVA 0x27aad20
IPlayerWMDs::IPlayerWMDs() = default;

// Linux XP2 RVA 0x279e9d0
const char* IPlayerWMDs::GetTypeName() { return "CachePlayerWMDs"; }

// Linux XP2 RVA 0x27aabf0
void IPlayerWMDs::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
