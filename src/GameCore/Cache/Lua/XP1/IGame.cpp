#include "GameCore/Cache/Lua/XP1/IGame.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280def0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State* L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}

// XP2 pending 0x280dfb0
int32_t IGame::lGetHistoryManager(lua_State * L) {
    /* XP2 assembly
    0x280dfb0: push   rbp
    0x280dfb1: push   rbx
    0x280dfb2: push   rax
    0x280dfb3: mov    rbx,rdi
    0x280dfb6: xor    ebp,ebp
    0x280dfb8: xor    esi,esi
    0x280dfba: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280dfbf: test   rax,rax
    0x280dfc2: je     280dfdc
    0x280dfc4: mov    rdi,rax
    0x280dfc7: call   1f6efb0 <GameCore::Cache::Game::Instance::GetHistoryManager() const@plt>
    0x280dfcc: mov    rdi,rbx
    0x280dfcf: mov    rsi,rax
    0x280dfd2: call   1e579c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::Push(lua_State*, GameCore::Cache::Game::History::Manager*)@plt>
    0x280dfd7: mov    ebp,0x1
    0x280dfdc: mov    eax,ebp
    0x280dfde: add    rsp,0x8
    0x280dfe2: pop    rbx
    0x280dfe3: pop    rbp
    0x280dfe4: ret
    */
    xp2::unimplemented(0x280dfb0);
}

// XP2 pending 0x280dff0
int32_t IGame::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x280dff0: push   rbp
    0x280dff1: push   rbx
    0x280dff2: push   rax
    0x280dff3: mov    rbx,rdi
    0x280dff6: xor    ebp,ebp
    0x280dff8: xor    esi,esi
    0x280dffa: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280dfff: test   rax,rax
    0x280e002: je     280e01c
    0x280e004: mov    rdi,rax
    0x280e007: call   1f3a0f0 <GameCore::Cache::Game::Instance::GetEras() const@plt>
    0x280e00c: mov    rdi,rbx
    0x280e00f: mov    rsi,rax
    0x280e012: call   1ea78f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::Push(lua_State*, GameCore::Cache::Game::Eras*)@plt>
    0x280e017: mov    ebp,0x1
    0x280e01c: mov    eax,ebp
    0x280e01e: add    rsp,0x8
    0x280e022: pop    rbx
    0x280e023: pop    rbp
    0x280e024: ret
    */
    xp2::unimplemented(0x280dff0);
}

// XP2 pending 0x280e030
int32_t IGame::lGetEmergencyManager(lua_State * L) {
    /* XP2 assembly
    0x280e030: push   rbp
    0x280e031: push   rbx
    0x280e032: push   rax
    0x280e033: mov    rbx,rdi
    0x280e036: xor    ebp,ebp
    0x280e038: xor    esi,esi
    0x280e03a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280e03f: test   rax,rax
    0x280e042: je     280e05c
    0x280e044: mov    rdi,rax
    0x280e047: call   1f644b0 <GameCore::Cache::Game::Instance::GetEmergencyManager()@plt>
    0x280e04c: mov    rdi,rbx
    0x280e04f: mov    rsi,rax
    0x280e052: call   1ebbab0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::Push(lua_State*, GameCore::Cache::Emergency::Manager*)@plt>
    0x280e057: mov    ebp,0x1
    0x280e05c: mov    eax,ebp
    0x280e05e: add    rsp,0x8
    0x280e062: pop    rbx
    0x280e063: pop    rbp
    0x280e064: ret
    */
    xp2::unimplemented(0x280e030);
}

// Linux XP2 RVA 0x280e070
IGame::IGame() = default;

} // namespace GameCore::Cache::Lua::XP1
