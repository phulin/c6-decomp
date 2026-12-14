#include "GameCore/Lua/XP1/IGame.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea400
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cea470
void IGame::RegisterMembers(lua_State* L) {
    GameCore::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetEras, "GetEras");
}

// XP2 pending 0x2cea490
int32_t IGame::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x2cea490: push   rbp
    0x2cea491: push   rbx
    0x2cea492: push   rax
    0x2cea493: mov    rbx,rdi
    0x2cea496: xor    ebp,ebp
    0x2cea498: xor    esi,esi
    0x2cea49a: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cea49f: test   rax,rax
    0x2cea4a2: je     2cea4b9
    0x2cea4a4: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x2cea4a9: mov    rdi,rbx
    0x2cea4ac: mov    rsi,rax
    0x2cea4af: call   1e538b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::Push(lua_State*, GameCore::Game::Eras*)@plt>
    0x2cea4b4: mov    ebp,0x1
    0x2cea4b9: mov    eax,ebp
    0x2cea4bb: add    rsp,0x8
    0x2cea4bf: pop    rbx
    0x2cea4c0: pop    rbp
    0x2cea4c1: ret
    */
    xp2::unimplemented(0x2cea490);
}

// Linux XP2 RVA 0x2cea4d0
IGame::IGame() = default;

} // namespace GameCore::Lua::XP1
