#include "GameCore/Lua/XP1/IPlayer.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea760
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayer>();
    GameCore::Lua::IPlayer::Register(L);
}

// Linux XP2 RVA 0x2cea7d0
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayer::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetGovernors", lGetGovernors);
}

// XP2 pending 0x2cea810
int32_t IPlayer::lGetGovernors(lua_State * L) {
    /* XP2 assembly
    0x2cea810: push   rbx
    0x2cea811: mov    rbx,rdi
    0x2cea814: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cea819: test   rax,rax
    0x2cea81c: je     2cea838
    0x2cea81e: mov    rdi,rax
    0x2cea821: call   1ea2c10 <GameCore::Player::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x2cea826: mov    rdi,rbx
    0x2cea829: mov    rsi,rax
    0x2cea82c: call   1e2d9b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::Push(lua_State*, GameCore::Player::Governors*)@plt>
    0x2cea831: mov    eax,0x1
    0x2cea836: pop    rbx
    0x2cea837: ret
    0x2cea838: xor    eax,eax
    0x2cea83a: pop    rbx
    0x2cea83b: ret
    */
    xp2::unimplemented(0x2cea810);
}

// Linux XP2 RVA 0x2cea840
IPlayer::IPlayer() = default;

} // namespace GameCore::Lua::XP1
