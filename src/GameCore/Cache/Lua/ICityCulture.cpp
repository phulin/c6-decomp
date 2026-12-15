#include "GameCore/Cache/Lua/ICityCulture.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2779c60
void ICityCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityCulture>();
}

// Linux XP2 RVA 0x2779ce0
void ICityCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilExpansion", lGetTurnsUntilExpansion);
    GameCore::Lua::detail::setMethod(L, t, "GetNextPlotCultureCost", lGetNextPlotCultureCost);
    GameCore::Lua::detail::setMethod(L, t, "GetNextPlot", lGetNextPlot);
    GameCore::Lua::detail::setMethod(L, t, "GetCurrentCulture", lGetCurrentCulture);
    GameCore::Lua::detail::setMethod(L, t, "GetCultureYield", lGetCultureYield);
    GameCore::Lua::detail::setMethod(L, t, "GetTourism", lGetTourism);
}

// XP2 pending 0x2779e30
int32_t ICityCulture::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2779e30: push   rbx
    0x2779e31: mov    rbx,rdi
    0x2779e34: mov    esi,0x1
    0x2779e39: mov    edx,0x1
    0x2779e3e: call   1ef81b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2779e43: mov    rdi,rax
    0x2779e46: call   1e18f70 <GameCore::Cache::City::Culture::GetCity() const@plt>
    0x2779e4b: mov    rdi,rbx
    0x2779e4e: mov    rsi,rax
    0x2779e51: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2779e56: mov    eax,0x1
    0x2779e5b: pop    rbx
    0x2779e5c: ret
    */
    xp2::unimplemented(0x2779e30);
}

// Linux XP2 RVA 0x2779e60
ICityCulture::ICityCulture() = default;

// XP2 pending 0x2779e80
int32_t ICityCulture::lGetTurnsUntilExpansion(lua_State * L) {
    /* XP2 assembly
    0x2779e80: mov    rsi,QWORD PTR [rip+0x1390731]        # 3b0a5b8 <GameCore::Cache::City::Culture::GetTurnsUntilExpansion() const+0x13f50c8>
    0x2779e87: xor    edx,edx
    0x2779e89: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779e80);
}

// XP2 pending 0x2779e90
int32_t ICityCulture::lGetNextPlotCultureCost(lua_State * L) {
    /* XP2 assembly
    0x2779e90: mov    rsi,QWORD PTR [rip+0x139ff41]        # 3b19dd8 <GameCore::Cache::City::Culture::GetNextPlotCultureCost() const+0x14048d8>
    0x2779e97: xor    edx,edx
    0x2779e99: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779e90);
}

// XP2 pending 0x2779ea0
int32_t ICityCulture::lGetNextPlot(lua_State * L) {
    /* XP2 assembly
    0x2779ea0: mov    rsi,QWORD PTR [rip+0x13a0b01]        # 3b1a9a8 <GameCore::Cache::City::Culture::GetNextPlot() const+0x1405498>
    0x2779ea7: xor    edx,edx
    0x2779ea9: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779ea0);
}

// XP2 pending 0x2779eb0
int32_t ICityCulture::lGetCurrentCulture(lua_State * L) {
    /* XP2 assembly
    0x2779eb0: mov    rsi,QWORD PTR [rip+0x138f319]        # 3b091d0 <GameCore::Cache::City::Culture::GetCurrentCulture() const+0x13f3cb0>
    0x2779eb7: xor    edx,edx
    0x2779eb9: jmp    1f4e9f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779eb0);
}

// XP2 pending 0x2779ec0
int32_t ICityCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x2779ec0: mov    rsi,QWORD PTR [rip+0x139d209]        # 3b170d0 <GameCore::Cache::City::Culture::GetCultureYield() const+0x1401b90>
    0x2779ec7: xor    edx,edx
    0x2779ec9: jmp    1f4e9f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779ec0);
}

// XP2 pending 0x2779ed0
int32_t ICityCulture::lGetTourism(lua_State * L) {
    /* XP2 assembly
    0x2779ed0: mov    rsi,QWORD PTR [rip+0x1397269]        # 3b11140 <GameCore::Cache::City::Culture::GetTourism() const+0x13fbbe0>
    0x2779ed7: xor    edx,edx
    0x2779ed9: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2779ed0);
}

// Linux XP2 RVA 0x2773e80
const char* ICityCulture::GetTypeName() { return "CacheCityCulture"; }

// Linux XP2 RVA 0x2779cd0
void ICityCulture::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
