#include "GameCore/Cache/Lua/XP2/IPlayerCulture.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28134d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCulture>();
}

// Linux XP2 RVA 0x2813540
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayerCulture::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilDominant", lGetTurnsUntilDominant);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilVictory", lGetTurnsUntilVictory);
    GameCore::Lua::detail::setMethod(L, t, "CanPolicyBeSlotted", lCanPolicyBeSlotted);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyBanned", lIsPolicyBanned);
    GameCore::Lua::detail::setMethod(L, t, "IsEverAutoThemable", lIsEverAutoThemable);
    GameCore::Lua::detail::setMethod(L, t, "IsAutoThemedEligible", lIsAutoThemedEligible);
}

// XP2 pending 0x2813660
int32_t IPlayerCulture::lGetTurnsUntilDominant(lua_State * L) {
    /* XP2 assembly
    0x2813660: push   r14
    0x2813662: push   rbx
    0x2813663: push   rax
    0x2813664: mov    rbx,rdi
    0x2813667: mov    esi,0x1
    0x281366c: mov    edx,0x1
    0x2813671: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2813676: mov    r14,rax
    0x2813679: mov    esi,0x2
    0x281367e: mov    rdi,rbx
    0x2813681: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2813686: mov    rdi,r14
    0x2813689: mov    esi,eax
    0x281368b: call   1fabc60 <GameCore::Cache::Player::Culture::GetTurnsUntilDominant(GameCore::PlayerTypes) const@plt>
    0x2813690: mov    rdi,rbx
    0x2813693: mov    esi,eax
    0x2813695: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x281369a: mov    eax,0x1
    0x281369f: add    rsp,0x8
    0x28136a3: pop    rbx
    0x28136a4: pop    r14
    0x28136a6: ret
    */
    xp2::unimplemented(0x2813660);
}

// XP2 pending 0x28136b0
int32_t IPlayerCulture::lGetTurnsUntilVictory(lua_State * L) {
    /* XP2 assembly
    0x28136b0: push   rbx
    0x28136b1: mov    rbx,rdi
    0x28136b4: mov    esi,0x1
    0x28136b9: mov    edx,0x1
    0x28136be: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28136c3: mov    rdi,rax
    0x28136c6: call   1fb6f80 <GameCore::Cache::Player::Culture::GetTurnsUntilVictory() const@plt>
    0x28136cb: mov    rdi,rbx
    0x28136ce: mov    esi,eax
    0x28136d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28136d5: mov    eax,0x1
    0x28136da: pop    rbx
    0x28136db: ret
    */
    xp2::unimplemented(0x28136b0);
}

// XP2 pending 0x28136e0
int32_t IPlayerCulture::lCanPolicyBeSlotted(lua_State * L) {
    /* XP2 assembly
    0x28136e0: push   r14
    0x28136e2: push   rbx
    0x28136e3: push   rax
    0x28136e4: mov    rbx,rdi
    0x28136e7: mov    esi,0x1
    0x28136ec: mov    edx,0x1
    0x28136f1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28136f6: mov    r14,rax
    0x28136f9: mov    esi,0x2
    0x28136fe: mov    rdi,rbx
    0x2813701: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813706: mov    rdi,rsp
    0x2813709: mov    esi,eax
    0x281370b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813710: mov    esi,DWORD PTR [rsp]
    0x2813713: mov    rdi,r14
    0x2813716: call   1e4bc20 <GameCore::Cache::Player::Culture::CanPolicyBeSlotted(GameCore::HashID) const@plt>
    0x281371b: movzx  esi,al
    0x281371e: mov    rdi,rbx
    0x2813721: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2813726: mov    eax,0x1
    0x281372b: add    rsp,0x8
    0x281372f: pop    rbx
    0x2813730: pop    r14
    0x2813732: ret
    */
    xp2::unimplemented(0x28136e0);
}

// XP2 pending 0x2813740
int32_t IPlayerCulture::lIsPolicyBanned(lua_State * L) {
    /* XP2 assembly
    0x2813740: push   r14
    0x2813742: push   rbx
    0x2813743: push   rax
    0x2813744: mov    rbx,rdi
    0x2813747: mov    esi,0x1
    0x281374c: mov    edx,0x1
    0x2813751: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2813756: mov    r14,rax
    0x2813759: mov    esi,0x2
    0x281375e: mov    rdi,rbx
    0x2813761: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813766: mov    rdi,rsp
    0x2813769: mov    esi,eax
    0x281376b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813770: mov    esi,DWORD PTR [rsp]
    0x2813773: mov    rdi,r14
    0x2813776: call   1f74240 <GameCore::Cache::Player::Culture::IsPolicyBanned(GameCore::HashID) const@plt>
    0x281377b: movzx  esi,al
    0x281377e: mov    rdi,rbx
    0x2813781: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2813786: mov    eax,0x1
    0x281378b: add    rsp,0x8
    0x281378f: pop    rbx
    0x2813790: pop    r14
    0x2813792: ret
    */
    xp2::unimplemented(0x2813740);
}

// XP2 pending 0x28137a0
int32_t IPlayerCulture::lIsAutoThemedEligible(lua_State * L) {
    /* XP2 assembly
    0x28137a0: push   r14
    0x28137a2: push   rbx
    0x28137a3: push   rax
    0x28137a4: mov    rbx,rdi
    0x28137a7: mov    esi,0x1
    0x28137ac: mov    edx,0x1
    0x28137b1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28137b6: mov    r14,rax
    0x28137b9: mov    esi,0x2
    0x28137be: mov    rdi,rbx
    0x28137c1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x28137c6: mov    rdi,r14
    0x28137c9: mov    esi,eax
    0x28137cb: call   1fb91e8 <GameCore::Cache::Player::Culture::IsEverAutoThemable(GameCore::BuildingTypes) const@plt>
    0x28137d0: movzx  esi,al
    0x28137d3: mov    rdi,rbx
    0x28137d6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x28137db: mov    eax,0x1
    0x28137e0: add    rsp,0x8
    0x28137e4: pop    rbx
    0x28137e5: pop    r14
    0x28137e7: ret
    */
    xp2::unimplemented(0x28137a0);
}

// Linux XP2 RVA 0x28137f0
IPlayerCulture::IPlayerCulture() = default;

// XP2 pending 0x2813810
int32_t IPlayerCulture::lIsEverAutoThemable(lua_State * L) {
    /* XP2 assembly
    0x2813810: mov    rsi,QWORD PTR [rip+0x13040e9]        # 3b17900 <GameCore::Cache::Player::Culture::IsEverAutoThemable(GameCore::BuildingTypes) const+0x134c7b0>
    0x2813817: xor    edx,edx
    0x2813819: jmp    1e299a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2813810);
}

} // namespace GameCore::Cache::Lua::XP2
