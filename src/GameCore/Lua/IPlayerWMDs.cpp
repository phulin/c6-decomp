#include "GameCore/Lua/IPlayerWMDs.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf370
void IPlayerWMDs::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetWeaponCount", lGetWeaponCount);
    GameCore::Lua::detail::setMethod(L, t, "CanDeployWMD", lCanDeployWMD);
    GameCore::Lua::detail::setMethod(L, t, "ChangeWeaponCount", lChangeWeaponCount);
}

// XP2 pending 0x2cdf400
int32_t IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x2cdf400: push   r14
    0x2cdf402: push   rbx
    0x2cdf403: push   rax
    0x2cdf404: mov    rbx,rdi
    0x2cdf407: mov    esi,0x1
    0x2cdf40c: mov    edx,0x1
    0x2cdf411: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf416: mov    r14,rax
    0x2cdf419: mov    esi,0x2
    0x2cdf41e: mov    rdi,rbx
    0x2cdf421: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf426: mov    rdi,r14
    0x2cdf429: mov    esi,eax
    0x2cdf42b: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2cdf430: mov    rdi,rbx
    0x2cdf433: mov    esi,eax
    0x2cdf435: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdf43a: mov    eax,0x1
    0x2cdf43f: add    rsp,0x8
    0x2cdf443: pop    rbx
    0x2cdf444: pop    r14
    0x2cdf446: ret
    */
    xp2::unimplemented(0x2cdf400);
}

// XP2 pending 0x2cdf450
int32_t IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    /* XP2 assembly
    0x2cdf450: push   rbp
    0x2cdf451: push   r14
    0x2cdf453: push   rbx
    0x2cdf454: mov    rbx,rdi
    0x2cdf457: mov    esi,0x1
    0x2cdf45c: mov    edx,0x1
    0x2cdf461: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf466: mov    r14,rax
    0x2cdf469: mov    esi,0x2
    0x2cdf46e: mov    rdi,rbx
    0x2cdf471: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf476: mov    ebp,eax
    0x2cdf478: mov    rdi,r14
    0x2cdf47b: mov    esi,ebp
    0x2cdf47d: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2cdf482: mov    rdi,rbx
    0x2cdf485: mov    esi,eax
    0x2cdf487: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdf48c: mov    rdi,r14
    0x2cdf48f: mov    esi,ebp
    0x2cdf491: call   1f29520 <GameCore::Player::WMDs::CanDeployWMD(GameCore::WMDTypes) const@plt>
    0x2cdf496: movzx  esi,al
    0x2cdf499: mov    rdi,rbx
    0x2cdf49c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdf4a1: mov    eax,0x1
    0x2cdf4a6: pop    rbx
    0x2cdf4a7: pop    r14
    0x2cdf4a9: pop    rbp
    0x2cdf4aa: ret
    */
    xp2::unimplemented(0x2cdf450);
}

// XP2 pending 0x2cdf4b0
int32_t IPlayerWMDs::lChangeWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x2cdf4b0: push   rbp
    0x2cdf4b1: push   r14
    0x2cdf4b3: push   rbx
    0x2cdf4b4: mov    rbx,rdi
    0x2cdf4b7: mov    esi,0x1
    0x2cdf4bc: mov    edx,0x1
    0x2cdf4c1: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf4c6: mov    r14,rax
    0x2cdf4c9: mov    esi,0x2
    0x2cdf4ce: mov    rdi,rbx
    0x2cdf4d1: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf4d6: mov    ebp,eax
    0x2cdf4d8: mov    esi,0x3
    0x2cdf4dd: mov    rdi,rbx
    0x2cdf4e0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdf4e5: mov    rdi,r14
    0x2cdf4e8: mov    esi,ebp
    0x2cdf4ea: mov    edx,eax
    0x2cdf4ec: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x2cdf4f1: xor    eax,eax
    0x2cdf4f3: pop    rbx
    0x2cdf4f4: pop    r14
    0x2cdf4f6: pop    rbp
    0x2cdf4f7: ret
    */
    xp2::unimplemented(0x2cdf4b0);
}

// Linux XP2 RVA 0x2cd6290
const char* IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }

// Linux XP2 RVA 0x2cdf500
void IPlayerWMDs::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
