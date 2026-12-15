#include "GameCore/Lua/IPlayerEras.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9b20
void IPlayerEras::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetEra", lGetEra);
    GameCore::Lua::detail::setMethod(L, t, "SetEra", lSetEra);
    GameCore::Lua::detail::setMethod(L, t, "SetStartingEra", lSetStartingEra);
}

// XP2 pending 0x2cd9bb0
int32_t IPlayerEras::lSetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9bb0: push   r14
    0x2cd9bb2: push   rbx
    0x2cd9bb3: push   rax
    0x2cd9bb4: mov    rbx,rdi
    0x2cd9bb7: mov    esi,0x1
    0x2cd9bbc: mov    edx,0x1
    0x2cd9bc1: call   1e4f3d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9bc6: mov    r14,rax
    0x2cd9bc9: mov    esi,0x2
    0x2cd9bce: mov    rdi,rbx
    0x2cd9bd1: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd9bd6: mov    rdi,r14
    0x2cd9bd9: mov    esi,eax
    0x2cd9bdb: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2cd9be0: xor    eax,eax
    0x2cd9be2: add    rsp,0x8
    0x2cd9be6: pop    rbx
    0x2cd9be7: pop    r14
    0x2cd9be9: ret
    */
    xp2::unimplemented(0x2cd9bb0);
}

// XP2 pending 0x2cd9bf0
int32_t IPlayerEras::lSetStartingEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9bf0: push   r14
    0x2cd9bf2: push   rbx
    0x2cd9bf3: push   rax
    0x2cd9bf4: mov    rbx,rdi
    0x2cd9bf7: mov    esi,0x1
    0x2cd9bfc: mov    edx,0x1
    0x2cd9c01: call   1e4f3d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9c06: mov    r14,rax
    0x2cd9c09: mov    esi,0x2
    0x2cd9c0e: mov    rdi,rbx
    0x2cd9c11: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd9c16: mov    rdi,r14
    0x2cd9c19: mov    esi,eax
    0x2cd9c1b: call   1ec4100 <GameCore::Player::Eras::SetStartingEra(GameCore::EraTypes)@plt>
    0x2cd9c20: xor    eax,eax
    0x2cd9c22: add    rsp,0x8
    0x2cd9c26: pop    rbx
    0x2cd9c27: pop    r14
    0x2cd9c29: ret
    */
    xp2::unimplemented(0x2cd9bf0);
}

// XP2 pending 0x2cd9c40
int32_t IPlayerEras::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9c40: mov    rsi,QWORD PTR [rip+0xe361d9]        # 3b0fe20 <GameCore::Player::Eras::GetEra() const+0x16ec830>
    0x2cd9c47: xor    edx,edx
    0x2cd9c49: jmp    1f7b2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Player::Eras::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd9c40);
}

// Linux XP2 RVA 0x2cd62d0
const char* IPlayerEras::GetTypeName() { return "PlayerEras"; }

// Linux XP2 RVA 0x2cd9c30
void IPlayerEras::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
