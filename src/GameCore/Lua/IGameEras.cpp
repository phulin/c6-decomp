#include "GameCore/Lua/IGameEras.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd080
void IGameEras::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameEras>();
}

// Linux XP2 RVA 0x2cbd100
void IGameEras::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCurrentEra", lGetCurrentEra);
    GameCore::Lua::detail::setMethod(L, t, "ChangePlayerEraScore", lChangePlayerEraScore);
}

// XP2 pending 0x2cbd170
int32_t IGameEras::lChangePlayerEraScore(lua_State * L) {
    /* XP2 assembly
    0x2cbd170: push   rbp
    0x2cbd171: push   rbx
    0x2cbd172: push   rax
    0x2cbd173: mov    rbp,rdi
    0x2cbd176: mov    esi,0x2
    0x2cbd17b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbd180: mov    ebx,eax
    0x2cbd182: mov    esi,0x3
    0x2cbd187: mov    rdi,rbp
    0x2cbd18a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbd18f: mov    ebp,eax
    0x2cbd191: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x2cbd196: test   al,al
    0x2cbd198: je     2cbd1ad
    0x2cbd19a: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x2cbd19f: xor    ecx,ecx
    0x2cbd1a1: mov    rdi,rax
    0x2cbd1a4: mov    esi,ebx
    0x2cbd1a6: mov    edx,ebp
    0x2cbd1a8: call   1e70230 <GameCore::Game::Eras::ChangeEraScore(GameCore::PlayerTypes, int, GameCore::Game::Eras::EraScoreTypes)@plt>
    0x2cbd1ad: xor    eax,eax
    0x2cbd1af: add    rsp,0x8
    0x2cbd1b3: pop    rbx
    0x2cbd1b4: pop    rbp
    0x2cbd1b5: ret
    */
    xp2::unimplemented(0x2cbd170);
}

// Linux XP2 RVA 0x2cbd1c0
IGameEras::IGameEras() = default;

// XP2 pending 0x2cbd1e0
int32_t IGameEras::lGetCurrentEra(lua_State * L) {
    /* XP2 assembly
    0x2cbd1e0: mov    rsi,QWORD PTR [rip+0xe57da9]        # 3b14f90 <GameCore::Game::Eras::GetCurrentEra() const+0x1a36ba0>
    0x2cbd1e7: xor    edx,edx
    0x2cbd1e9: jmp    1edeee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Game::Eras::*)() const)@plt>
    */
    xp2::unimplemented(0x2cbd1e0);
}

// Linux XP2 RVA 0x2cbd0f0
void IGameEras::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbd340
const char* IGameEras::GetTypeName() { return "GameEras"; }

} // namespace GameCore::Lua
