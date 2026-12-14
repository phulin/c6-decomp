#include "GameCore/Cache/Lua/XP2/IGame.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812670
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x28126e0
void IGame::RegisterMembers(lua_State* L) {
    GameCore::Cache::Lua::XP1::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetWorldCongress, "GetWorldCongress");
}

// XP2 pending 0x2812700
int32_t IGame::lGetWorldCongress(lua_State * L) {
    /* XP2 assembly
    0x2812700: push   rbp
    0x2812701: push   rbx
    0x2812702: push   rax
    0x2812703: mov    rbx,rdi
    0x2812706: xor    ebp,ebp
    0x2812708: xor    esi,esi
    0x281270a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x281270f: test   rax,rax
    0x2812712: je     2812729
    0x2812714: call   1e88480 <GameCore::Cache::Congress::Manager::Edit()@plt>
    0x2812719: mov    rdi,rbx
    0x281271c: mov    rsi,rax
    0x281271f: call   1eb9fd0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::Push(lua_State*, GameCore::Cache::Congress::Manager*)@plt>
    0x2812724: mov    ebp,0x1
    0x2812729: mov    eax,ebp
    0x281272b: add    rsp,0x8
    0x281272f: pop    rbx
    0x2812730: pop    rbp
    0x2812731: ret
    */
    xp2::unimplemented(0x2812700);
}

// Linux XP2 RVA 0x2812740
IGame::IGame() = default;

} // namespace GameCore::Cache::Lua::XP2
