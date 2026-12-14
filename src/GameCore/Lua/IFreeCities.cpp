#include "GameCore/Lua/IFreeCities.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb2330
void IFreeCities::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetIndex", lGetIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetPlot", lGetPlot);
    GameCore::Lua::detail::setMethod(L, t, "GetUrbanDefenses", lGetUrbanDefenses);
}

// XP2 pending 0x2cb2450
int32_t IFreeCities::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2cb2450: push   rbx
    0x2cb2451: mov    rbx,rdi
    0x2cb2454: mov    esi,0x1
    0x2cb2459: mov    edx,0x1
    0x2cb245e: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb2463: mov    rdi,rax
    0x2cb2466: call   1f1dba0 <GameCore::FreeCities::Instance::GetLocation() const@plt>
    0x2cb246b: mov    rdi,rbx
    0x2cb246e: mov    rsi,rax
    0x2cb2471: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2cb2476: mov    eax,0x1
    0x2cb247b: pop    rbx
    0x2cb247c: ret
    */
    xp2::unimplemented(0x2cb2450);
}

// XP2 pending 0x2cb2480
int32_t IFreeCities::lGetPlot(lua_State * L) {
    /* XP2 assembly
    0x2cb2480: push   rbp
    0x2cb2481: push   r15
    0x2cb2483: push   r14
    0x2cb2485: push   r12
    0x2cb2487: push   rbx
    0x2cb2488: mov    r15,rdi
    0x2cb248b: mov    r14d,0x1
    0x2cb2491: mov    esi,0x1
    0x2cb2496: mov    edx,0x1
    0x2cb249b: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb24a0: mov    rbp,rax
    0x2cb24a3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cb24a8: mov    rbx,rax
    0x2cb24ab: mov    rax,QWORD PTR [rbx]
    0x2cb24ae: mov    r12,QWORD PTR [rax+0x78]
    0x2cb24b2: mov    rdi,rbp
    0x2cb24b5: call   1f1dba0 <GameCore::FreeCities::Instance::GetLocation() const@plt>
    0x2cb24ba: mov    rdi,rbx
    0x2cb24bd: mov    rsi,rax
    0x2cb24c0: call   r12
    0x2cb24c3: test   rax,rax
    0x2cb24c6: je     2cb24d5
    0x2cb24c8: mov    rdi,r15
    0x2cb24cb: mov    rsi,rax
    0x2cb24ce: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cb24d3: jmp    2cb24d8
    0x2cb24d5: xor    r14d,r14d
    0x2cb24d8: mov    eax,r14d
    0x2cb24db: pop    rbx
    0x2cb24dc: pop    r12
    0x2cb24de: pop    r14
    0x2cb24e0: pop    r15
    0x2cb24e2: pop    rbp
    0x2cb24e3: ret
    */
    xp2::unimplemented(0x2cb2480);
}

// XP2 pending 0x2cb2500
int32_t IFreeCities::lGetIndex(lua_State * L) {
    /* XP2 assembly
    0x2cb2500: mov    rsi,QWORD PTR [rip+0xe567c1]        # 3b08cc8 <GameCore::FreeCities::Instance::GetIndex() const+0xe56638>
    0x2cb2507: xor    edx,edx
    0x2cb2509: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cb2500);
}

// XP2 pending 0x2cb2510
int32_t IFreeCities::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2cb2510: mov    rsi,QWORD PTR [rip+0xe63011]        # 3b15528 <GameCore::FreeCities::Instance::GetX() const+0xe62e88>
    0x2cb2517: xor    edx,edx
    0x2cb2519: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cb2510);
}

// XP2 pending 0x2cb2520
int32_t IFreeCities::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2cb2520: mov    rsi,QWORD PTR [rip+0xe57d61]        # 3b0a288 <GameCore::FreeCities::Instance::GetY() const+0xe57bd8>
    0x2cb2527: xor    edx,edx
    0x2cb2529: jmp    1f8ddd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cb2520);
}

// XP2 pending 0x2cb2530
int32_t IFreeCities::lGetUrbanDefenses(lua_State * L) {
    /* XP2 assembly
    0x2cb2530: mov    rsi,QWORD PTR [rip+0xe5cf29]        # 3b0f460 <GameCore::FreeCities::Instance::GetUrbanDefenses() const+0x19a7c00>
    0x2cb2537: xor    edx,edx
    0x2cb2539: jmp    1eb4ee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::FreeCities::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cb2530);
}

} // namespace GameCore::Lua
